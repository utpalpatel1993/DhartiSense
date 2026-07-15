/**
 * RS485 Modbus soil NPK/pH/EC driver (stub).
 * Production: publish into app_sensor_readings_t → DATA_CONTRACT JSON.
 * Prototype alternative: Raspberry Pi USB–RS485 (see pi/README.md).
 */

#include "rs485_npk.h"

#include "esp_log.h"

static const char *TAG = "rs485_npk";

static uart_port_t s_uart = UART_NUM_MAX;
static gpio_num_t s_de_re = GPIO_NUM_NC;

esp_err_t rs485_npk_init(uart_port_t uart, gpio_num_t de_re_pin)
{
    s_uart = uart;
    s_de_re = de_re_pin;

    /* TODO: Configure UART (TX/RX pins from app_config), MAX485 DE/RE GPIO,
     * and Modbus RTU master context for the 7-in-1 soil sensor. */
    ESP_LOGW(TAG, "RS485 NPK sensor not implemented — stub only");
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t rs485_npk_read(float *n, float *p, float *k, float *ph, float *ec)
{
    if (n == NULL || p == NULL || k == NULL || ph == NULL || ec == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    /* TODO: Issue Modbus holding-register reads and scale per sensor datasheet. */
    (void)s_uart;
    (void)s_de_re;

    return ESP_ERR_NOT_SUPPORTED;
}
