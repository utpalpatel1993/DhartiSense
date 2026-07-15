#include "app_logging.h"

#include "app_config.h"

#include "esp_log.h"

static const char *TAG = "dhartisense";

void app_log_banner(void)
{
    ESP_LOGI(TAG, "DhartiSense v%s — Farmer's Friend field node (L1)", DHARTISENSE_VERSION);
    ESP_LOGI(TAG, "Bench: serial log | Prod: MQTT/HTTPS (DATA_CONTRACT)");
    ESP_LOGI(TAG, "DHT22 GPIO%d | Soil ADC ch%d/ch%d | sample %lu ms",
             app_config_dht_pin(),
             app_config_soil_ch1(),
             app_config_soil_ch2(),
             (unsigned long)app_config_sample_period_ms());
}

void app_log_sensor_line(const app_sensor_readings_t *r)
{
    if (r == NULL) {
        return;
    }

    if (r->dht_ok && r->npk_available) {
        ESP_LOGI(TAG, "T=%.1fC H=%.1f%% SOIL1=%d SOIL2=%d N=%.0f P=%.0f K=%.0f pH=%.1f EC=%.2f",
                 r->temperature_c,
                 r->humidity_pct,
                 r->soil_raw1,
                 r->soil_raw2,
                 r->nitrogen,
                 r->phosphorus,
                 r->potassium,
                 r->ph,
                 r->ec);
        return;
    }

    if (r->dht_ok) {
        ESP_LOGI(TAG, "T=%.1fC H=%.1f%% SOIL1=%d SOIL2=%d N=NA P=NA K=NA pH=NA EC=NA",
                 r->temperature_c,
                 r->humidity_pct,
                 r->soil_raw1,
                 r->soil_raw2);
        return;
    }

    ESP_LOGW(TAG, "DHT read failed | SOIL1=%d SOIL2=%d N=NA P=NA K=NA pH=NA EC=NA",
             r->soil_raw1, r->soil_raw2);
}
