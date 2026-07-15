/**
 * DhartiSense field node entry (Farmer's Friend L1).
 *
 * Current: NVS + sensors + serial log (bench bring-up).
 * Next: MQTT/HTTPS publish of DATA_CONTRACT readings; deep sleep for solar.
 * App and cloud never talk to this MCU directly — only via gateway/API.
 */

#include "app_config.h"
#include "app_logging.h"
#include "app_sensors.h"

#include "esp_event.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"

static const char *TAG = "main";

static void sensor_task(void *arg)
{
    (void)arg;
    app_sensor_readings_t readings;

    while (true) {
        if (app_sensors_read(&readings) == ESP_OK) {
            /* Bench path: serial. Production: publish JSON then sleep. */
            app_log_sensor_line(&readings);
        }
        vTaskDelay(pdMS_TO_TICKS(app_config_sample_period_ms()));
    }
}

void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    ESP_ERROR_CHECK(esp_event_loop_create_default());

    app_config_init();
    app_log_banner();

    ESP_ERROR_CHECK(app_sensors_init());

    xTaskCreate(sensor_task, "sensor_task", 4096, NULL, 5, NULL);

    ESP_LOGI(TAG, "Sensor task started (serial bring-up; sync layer TBD)");
}
