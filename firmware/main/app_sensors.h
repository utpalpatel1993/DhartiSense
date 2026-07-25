#pragma once

/**
 * Sensor orchestration for the DhartiSense field node (Farmer's Friend L1).
 *
 * Readings map to the cloud JSON contract in docs/DATA_CONTRACT.md.
 * Serial logging is for bench bring-up; production path is MQTT/HTTPS publish.
 */

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Canonical in-memory reading — keep fields aligned with DATA_CONTRACT.md */
typedef struct {
    bool dht_ok;
    float temperature_c;   /* air.temp_c */
    float humidity_pct;    /* air.rh_pct */

    int soil_raw1;         /* soil.moisture_raw_1 */
    int soil_raw2;         /* soil.moisture_raw_2 */

    bool npk_available;    /* npk.available */
    float nitrogen;        /* npk.n_mg_kg */
    float phosphorus;      /* npk.p_mg_kg */
    float potassium;       /* npk.k_mg_kg */
    float ph;              /* soil.ph */
    float ec;              /* soil.ec_ms_cm (from probe µS/cm / 1000) */
    float soil_moisture_pct; /* from RS485 probe when available */
    float soil_temp_c;       /* from RS485 probe when available */
} app_sensor_readings_t;

esp_err_t app_sensors_init(void);
esp_err_t app_sensors_read(app_sensor_readings_t *out);

#ifdef __cplusplus
}
#endif
