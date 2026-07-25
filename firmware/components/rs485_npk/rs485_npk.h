#pragma once

/**
 * RS485 Modbus RTU soil probe (NPK, pH, EC, moisture, soil temp).
 * Supports common 7-in-1 maps (JXCT-style + sequential 0x0000).
 * Values feed app_sensor_readings_t → DATA_CONTRACT.
 */

#include <stdbool.h>

#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float moisture_pct; /* soil moisture % */
    float temp_c;       /* soil temperature °C */
    float ec_us_cm;     /* conductivity µS/cm */
    float ph;
    float nitrogen;     /* mg/kg */
    float phosphorus;
    float potassium;
} rs485_npk_sample_t;

esp_err_t rs485_npk_init(uart_port_t uart,
                         gpio_num_t tx_pin,
                         gpio_num_t rx_pin,
                         gpio_num_t de_re_pin,
                         uint32_t baud);
esp_err_t rs485_npk_read(rs485_npk_sample_t *out);

#ifdef __cplusplus
}
#endif
