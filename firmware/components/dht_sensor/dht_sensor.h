#pragma once

#include "driver/gpio.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t dht_sensor_init(gpio_num_t pin);
esp_err_t dht_sensor_read(float *temperature_c, float *humidity_pct);

#ifdef __cplusplus
}
#endif
