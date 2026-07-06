#include "dht_sensor.h"

#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "dht_sensor";

static gpio_num_t s_pin = GPIO_NUM_NC;
static portMUX_TYPE s_dht_mux = portMUX_INITIALIZER_UNLOCKED;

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

static esp_err_t read_bits(uint8_t data[5])
{
    for (int i = 0; i < 40; i++) {
        esp_err_t err = wait_level(1, DHT_TIMEOUT_US);
        if (err != ESP_OK) {
            return err;
        }
        err = wait_level(0, DHT_TIMEOUT_US);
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

esp_err_t dht_sensor_init(gpio_num_t pin)
{
    s_pin = pin;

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

    taskENTER_CRITICAL(&s_dht_mux);
    gpio_set_direction(s_pin, GPIO_MODE_OUTPUT);
    gpio_set_level(s_pin, 0);
    esp_rom_delay_us(2000);
    gpio_set_level(s_pin, 1);
    esp_rom_delay_us(30);
    gpio_set_direction(s_pin, GPIO_MODE_INPUT);
    taskEXIT_CRITICAL(&s_dht_mux);

    if (wait_level(0, DHT_TIMEOUT_US) != ESP_OK) {
        return ESP_ERR_TIMEOUT;
    }
    if (wait_level(1, DHT_TIMEOUT_US) != ESP_OK) {
        return ESP_ERR_TIMEOUT;
    }
    if (wait_level(0, DHT_TIMEOUT_US) != ESP_OK) {
        return ESP_ERR_TIMEOUT;
    }

    uint8_t data[5] = {0};
    esp_err_t err = read_bits(data);
    if (err != ESP_OK) {
        return err;
    }

    uint8_t checksum = (uint8_t)(data[0] + data[1] + data[2] + data[3]);
    if (checksum != data[4]) {
        ESP_LOGW(TAG, "Checksum mismatch");
        return ESP_ERR_INVALID_CRC;
    }

    uint16_t hum_raw = ((uint16_t)data[0] << 8) | data[1];
    int16_t temp_raw = (int16_t)(((uint16_t)data[2] << 8) | data[3]);

    *humidity_pct = hum_raw / 10.0f;
    *temperature_c = temp_raw / 10.0f;

    return ESP_OK;
}
