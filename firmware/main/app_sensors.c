/**
 * Orchestrates DHT22, soil ADC, and optional RS485 NPK.
 * Output maps to docs/DATA_CONTRACT.md for Pi/cloud/mobile.
 */

#include "app_sensors.h"

#include "app_config.h"

#include "dht_sensor.h"
#include "rs485_npk.h"
#include "soil_moisture.h"

#include "esp_log.h"

static const char *TAG = "app_sensors";

esp_err_t app_sensors_init(void)
{
    esp_err_t err;

    err = dht_sensor_init(app_config_dht_pin());
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "DHT init failed: %s", esp_err_to_name(err));
        return err;
    }

    err = soil_moisture_set_atten(app_config_adc_atten());
    if (err != ESP_OK) {
        return err;
    }

    err = soil_moisture_init(app_config_soil_ch1(),
                             app_config_soil_ch2_enabled()
                                 ? app_config_soil_ch2()
                                 : SOIL_MOISTURE_CH_DISABLED);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Soil moisture init failed: %s", esp_err_to_name(err));
        return err;
    }

    if (app_config_rs485_enabled()) {
        err = rs485_npk_init(app_config_rs485_uart(),
                             app_config_rs485_tx_pin(),
                             app_config_rs485_rx_pin(),
                             app_config_rs485_de_re_pin(),
                             app_config_rs485_baud());
        if (err != ESP_OK) {
            ESP_LOGW(TAG, "RS485 NPK init: %s", esp_err_to_name(err));
        }
    }

    ESP_LOGI(TAG, "Sensors initialized");
    return ESP_OK;
}

esp_err_t app_sensors_read(app_sensor_readings_t *out)
{
    if (out == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    out->dht_ok = false;
    out->npk_available = false;
    out->soil_raw1 = -1;
    out->soil_raw2 = -1;
    out->soil_moisture_pct = 0.0f;
    out->soil_temp_c = 0.0f;

    float temp = 0.0f;
    float hum = 0.0f;
    esp_err_t err = dht_sensor_read(&temp, &hum);
    if (err == ESP_OK) {
        out->dht_ok = true;
        out->temperature_c = temp;
        out->humidity_pct = hum;
    }

    int raw1 = -1;
    int raw2 = -1;
    err = soil_moisture_read_raw(&raw1, &raw2);
    if (err == ESP_OK) {
        out->soil_raw1 = raw1;
        out->soil_raw2 = raw2;
    }

    if (app_config_rs485_enabled()) {
        rs485_npk_sample_t sample;
        err = rs485_npk_read(&sample);
        if (err == ESP_OK) {
            out->npk_available = true;
            out->nitrogen = sample.nitrogen;
            out->phosphorus = sample.phosphorus;
            out->potassium = sample.potassium;
            out->ph = sample.ph;
            out->ec = sample.ec_us_cm / 1000.0f; /* µS/cm → mS/cm */
            out->soil_moisture_pct = sample.moisture_pct;
            out->soil_temp_c = sample.temp_c;
        } else {
            ESP_LOGW(TAG, "RS485 read failed: %s (check A/B, DE/RE, probe 5V, common GND)",
                     esp_err_to_name(err));
        }
    }

    return ESP_OK;
}
