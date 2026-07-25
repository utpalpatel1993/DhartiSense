#include "app_config.h"

/*
 * Pin and timing defaults for ESP32 DevKit (production field node).
 * Pi prototype uses different wiring — see pi/README.md.
 * Override via NVS later; keep in sync with docs/SCHEMATIC.md.
 */

static gpio_num_t s_dht_pin = GPIO_NUM_4;

static adc_channel_t s_soil_ch1 = ADC_CHANNEL_6; /* GPIO34 */
static adc_channel_t s_soil_ch2 = ADC_CHANNEL_7; /* GPIO35 */
/* Enable when a second probe is wired to GPIO35 */
static bool s_soil_ch2_enabled = false;

static adc_atten_t s_adc_atten = ADC_ATTEN_DB_12;

/* Calibration: raw ADC at air-dry and fully wet probe tips (tune per sensor) */
static int s_soil_dry_raw = 2800;
static int s_soil_wet_raw = 1200;

static bool s_rs485_enabled = true;
static uart_port_t s_rs485_uart = UART_NUM_1;
static gpio_num_t s_rs485_tx = GPIO_NUM_17;
static gpio_num_t s_rs485_rx = GPIO_NUM_16;
static gpio_num_t s_rs485_de_re = GPIO_NUM_18;
static uint32_t s_rs485_baud = 4800; /* many Amazon 7-in-1 clones default to 4800 */

static uint32_t s_sample_period_ms = 5000;

void app_config_init(void)
{
    /* Reserved for future NVS-backed overrides */
}

gpio_num_t app_config_dht_pin(void) { return s_dht_pin; }

adc_channel_t app_config_soil_ch1(void) { return s_soil_ch1; }
adc_channel_t app_config_soil_ch2(void) { return s_soil_ch2; }
bool app_config_soil_ch2_enabled(void) { return s_soil_ch2_enabled; }
adc_atten_t app_config_adc_atten(void) { return s_adc_atten; }
int app_config_soil_dry_raw(void) { return s_soil_dry_raw; }
int app_config_soil_wet_raw(void) { return s_soil_wet_raw; }

bool app_config_rs485_enabled(void) { return s_rs485_enabled; }
uart_port_t app_config_rs485_uart(void) { return s_rs485_uart; }
gpio_num_t app_config_rs485_tx_pin(void) { return s_rs485_tx; }
gpio_num_t app_config_rs485_rx_pin(void) { return s_rs485_rx; }
gpio_num_t app_config_rs485_de_re_pin(void) { return s_rs485_de_re; }
uint32_t app_config_rs485_baud(void) { return s_rs485_baud; }

uint32_t app_config_sample_period_ms(void) { return s_sample_period_ms; }
