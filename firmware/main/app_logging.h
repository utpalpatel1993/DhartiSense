#pragma once

#include "app_sensors.h"

#ifdef __cplusplus
extern "C" {
#endif

void app_log_banner(void);
void app_log_sensor_line(const app_sensor_readings_t *readings);

#ifdef __cplusplus
}
#endif
