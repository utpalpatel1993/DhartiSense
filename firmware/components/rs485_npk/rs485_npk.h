#pragma once

/**
 * RS485 Modbus RTU soil probe (NPK, pH, EC, moisture, soil temp).
 * Stub until Modbus frames match the purchased sensor datasheet.
 * Values feed app_sensor_readings_t → DATA_CONTRACT npk/soil fields.
 */

#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t rs485_npk_init(uart_port_t uart, gpio_num_t de_re_pin);
esp_err_t rs485_npk_read(float *n, float *p, float *k, float *ph, float *ec);

#ifdef __cplusplus
}
#endif
