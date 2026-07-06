#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    bool dht_ok;
    float temperature_c;
    float humidity_pct;

    int soil_raw1;
    int soil_raw2;

    bool npk_available;
    float nitrogen;
    float phosphorus;
    float potassium;
    float ph;
    float ec;
} app_sensor_readings_t;

esp_err_t app_sensors_init(void);
esp_err_t app_sensors_read(app_sensor_readings_t *out);

#ifdef __cplusplus
}
#endif
