#pragma once

/**
 * Pin map, timing, and calibration for the DhartiSense field node.
 * Production target: solar ESP32 (Farmer's Friend L1). Bench: USB DevKit.
 * See docs/SCHEMATIC.md and docs/PRODUCT_VISION.md.
 */

#include <stdbool.h>
#include <stdint.h>

#include "driver/gpio.h"
#include "driver/uart.h"
#include "hal/adc_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DHARTISENSE_VERSION "0.1.0"

void app_config_init(void);

/* DHT22 — ambient air */
gpio_num_t app_config_dht_pin(void);

/* Soil moisture (ADC1) */
adc_channel_t app_config_soil_ch1(void);
adc_channel_t app_config_soil_ch2(void);
bool app_config_soil_ch2_enabled(void);
adc_atten_t app_config_adc_atten(void);
int app_config_soil_dry_raw(void);
int app_config_soil_wet_raw(void);

/* RS485 NPK/pH/EC (optional; Modbus stub until driver lands) */
bool app_config_rs485_enabled(void);
uart_port_t app_config_rs485_uart(void);
gpio_num_t app_config_rs485_tx_pin(void);
gpio_num_t app_config_rs485_rx_pin(void);
gpio_num_t app_config_rs485_de_re_pin(void);
uint32_t app_config_rs485_baud(void);

/* Timing */
uint32_t app_config_sample_period_ms(void);

#ifdef __cplusplus
}
#endif
