#include "app_logging.h"

#include "app_config.h"

#include "esp_log.h"

static const char *TAG = "dhartisense";

void app_log_banner(void)
{
    ESP_LOGI(TAG, "DhartiSense v%s — Farmer's Friend field node (L1)", DHARTISENSE_VERSION);
    ESP_LOGI(TAG, "Bench: serial log | Prod: MQTT/HTTPS (DATA_CONTRACT)");
    ESP_LOGI(TAG, "DHT22 GPIO%d | RS485 Modbus | sample %lu ms",
             app_config_dht_pin(),
             (unsigned long)app_config_sample_period_ms());
    ESP_LOGI(TAG,
             "Units: T/SOIL_T=C | H=%%RH | SOIL_M=%% | N/P/K=mg/kg | pH | EC=mS/cm");
}

void app_log_sensor_line(const app_sensor_readings_t *r)
{
    if (r == NULL) {
        return;
    }

    if (r->dht_ok && r->npk_available) {
        ESP_LOGI(TAG,
                 "T=%.1f C | H=%.1f %%RH | SOIL_M=%.1f %% | SOIL_T=%.1f C | "
                 "N=%.0f mg/kg | P=%.0f mg/kg | K=%.0f mg/kg | pH=%.2f | EC=%.2f mS/cm",
                 r->temperature_c,
                 r->humidity_pct,
                 r->soil_moisture_pct,
                 r->soil_temp_c,
                 r->nitrogen,
                 r->phosphorus,
                 r->potassium,
                 r->ph,
                 r->ec);
        return;
    }

    if (r->dht_ok) {
        ESP_LOGI(TAG, "T=%.1f C | H=%.1f %%RH | SOIL1=%d | N/P/K/pH/EC=NA",
                 r->temperature_c,
                 r->humidity_pct,
                 r->soil_raw1);
        return;
    }

    if (r->npk_available) {
        ESP_LOGI(TAG,
                 "DHT fail | SOIL_M=%.1f %% | SOIL_T=%.1f C | "
                 "N=%.0f mg/kg | P=%.0f mg/kg | K=%.0f mg/kg | pH=%.2f | EC=%.2f mS/cm",
                 r->soil_moisture_pct,
                 r->soil_temp_c,
                 r->nitrogen,
                 r->phosphorus,
                 r->potassium,
                 r->ph,
                 r->ec);
        return;
    }

    ESP_LOGW(TAG, "DHT read failed | SOIL1=%d | N/P/K/pH/EC=NA",
             r->soil_raw1);
}
