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
        err = rs485_npk_init(app_config_rs485_uart(), app_config_rs485_de_re_pin());
        if (err != ESP_OK && err != ESP_ERR_NOT_SUPPORTED) {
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
        float n = 0, p = 0, k = 0, ph = 0, ec = 0;
        err = rs485_npk_read(&n, &p, &k, &ph, &ec);
        if (err == ESP_OK) {
            out->npk_available = true;
            out->nitrogen = n;
            out->phosphorus = p;
            out->potassium = k;
            out->ph = ph;
            out->ec = ec;
        }
    }

    return ESP_OK;
}
