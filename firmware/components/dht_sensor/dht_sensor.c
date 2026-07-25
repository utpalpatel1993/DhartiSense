#include "dht_sensor.h"

#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "dht_sensor";

static gpio_num_t s_pin = GPIO_NUM_NC;
static portMUX_TYPE s_dht_mux = portMUX_INITIALIZER_UNLOCKED;

/* Last good sample — used when a bit-bang CRC fails mid-run */
static bool s_have_last = false;
static float s_last_temp = 0.0f;
static float s_last_hum = 0.0f;

#define DHT_TIMEOUT_US 1000

static esp_err_t wait_level(int level, int timeout_us)
{
    int elapsed = 0;
    while (gpio_get_level(s_pin) != level) {
        if (elapsed++ > timeout_us) {
            return ESP_ERR_TIMEOUT;
        }
        esp_rom_delay_us(1);
    }
    return ESP_OK;
}

/*
 * DHT22 bit: ~50 us low, then high (~26 us = 0, ~70 us = 1).
 * Must run with interrupts masked — FreeRTOS preemption corrupts pulse timing.
 */
static esp_err_t read_bits(uint8_t data[5])
{
    for (int i = 0; i < 40; i++) {
        esp_err_t err = wait_level(0, DHT_TIMEOUT_US);
        if (err != ESP_OK) {
            return err;
        }
        err = wait_level(1, DHT_TIMEOUT_US);
        if (err != ESP_OK) {
            return err;
        }

        int high_us = 0;
        while (gpio_get_level(s_pin) == 1) {
            if (high_us++ > DHT_TIMEOUT_US) {
                return ESP_ERR_TIMEOUT;
            }
            esp_rom_delay_us(1);
        }

        data[i / 8] <<= 1;
        if (high_us > 40) {
            data[i / 8] |= 1;
        }
    }
    return ESP_OK;
}

static esp_err_t read_once(float *temperature_c, float *humidity_pct)
{
    taskENTER_CRITICAL(&s_dht_mux);

    gpio_set_direction(s_pin, GPIO_MODE_OUTPUT_OD);
    gpio_set_level(s_pin, 0);
    esp_rom_delay_us(2000);
    gpio_set_level(s_pin, 1);
    esp_rom_delay_us(30);
    gpio_set_direction(s_pin, GPIO_MODE_INPUT);

    esp_err_t err = wait_level(0, DHT_TIMEOUT_US);
    if (err == ESP_OK) {
        err = wait_level(1, DHT_TIMEOUT_US);
    }
    if (err == ESP_OK) {
        err = wait_level(0, DHT_TIMEOUT_US);
    }

    uint8_t data[5] = {0};
    if (err == ESP_OK) {
        err = read_bits(data);
    }

    taskEXIT_CRITICAL(&s_dht_mux);

    if (err != ESP_OK) {
        return err;
    }

    uint8_t checksum = (uint8_t)(data[0] + data[1] + data[2] + data[3]);
    if (checksum != data[4]) {
        ESP_LOGD(TAG, "Checksum mismatch (%02X %02X %02X %02X %02X)",
                 data[0], data[1], data[2], data[3], data[4]);
        return ESP_ERR_INVALID_CRC;
    }

    if (data[0] == 0 && data[1] == 0 && data[2] == 0 && data[3] == 0) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    uint16_t hum_raw = ((uint16_t)data[0] << 8) | data[1];
    uint16_t temp_u = ((uint16_t)data[2] << 8) | data[3];
    float temp_c = (temp_u & 0x7FFF) / 10.0f;
    if (temp_u & 0x8000) {
        temp_c = -temp_c;
    }

    /* Sanity: reject absurd room-ish outliers from bit errors that pass CRC */
    float hum = hum_raw / 10.0f;
    if (hum > 100.0f || temp_c < -40.0f || temp_c > 80.0f) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    *humidity_pct = hum;
    *temperature_c = temp_c;
    return ESP_OK;
}

esp_err_t dht_sensor_init(gpio_num_t pin)
{
    s_pin = pin;
    s_have_last = false;

    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << pin,
        .mode = GPIO_MODE_INPUT_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    esp_err_t err = gpio_config(&cfg);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "gpio_config failed: %s", esp_err_to_name(err));
        return err;
    }

    gpio_set_level(pin, 1);
    ESP_LOGI(TAG, "DHT22 on GPIO%d", pin);
    return ESP_OK;
}

esp_err_t dht_sensor_read(float *temperature_c, float *humidity_pct)
{
    if (temperature_c == NULL || humidity_pct == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (s_pin == GPIO_NUM_NC) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t err = read_once(temperature_c, humidity_pct);
    if (err == ESP_OK) {
        s_last_temp = *temperature_c;
        s_last_hum = *humidity_pct;
        s_have_last = true;
        return ESP_OK;
    }

    /* Bit-bang is sensitive to bus/CPU load (RS485). Reuse last good sample. */
    if (s_have_last) {
        *temperature_c = s_last_temp;
        *humidity_pct = s_last_hum;
        ESP_LOGD(TAG, "Using last good DHT (err=%s)", esp_err_to_name(err));
        return ESP_OK;
    }

    if (err == ESP_ERR_INVALID_CRC) {
        ESP_LOGW(TAG, "Checksum mismatch (no prior sample)");
    }
    return err;
}
