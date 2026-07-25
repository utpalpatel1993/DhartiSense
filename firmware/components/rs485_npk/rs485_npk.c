/**
 * RS485 Modbus RTU master for common 7-in-1 soil probes.
 * Uses ESP-IDF UART_MODE_RS485_HALF_DUPLEX (DE/RE via RTS).
 */

#include "rs485_npk.h"

#include <stdio.h>
#include <string.h>

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "rs485_npk";

static uart_port_t s_uart = UART_NUM_MAX;
static bool s_ready = false;
static int s_map = -1; /* 0 = JXCT, 1 = sequential, -1 = auto */
static uint8_t s_slave = 0x01;
static uint32_t s_baud = 9600;
static int s_fail_log_countdown = 0;

#define MODBUS_FC_READ_HOLDING 0x03
#define RX_TIMEOUT_MS 1000

#define REG_PH_JXCT 0x0006
#define REG_MOIST_JXCT 0x0012
#define REG_EC_JXCT 0x0015
#define REG_N_JXCT 0x001E
#define REG_SEQ_BASE 0x0000

static uint16_t modbus_crc16(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

static void log_hex(const char *label, const uint8_t *buf, int n)
{
    if (n <= 0) {
        ESP_LOGW(TAG, "%s: (no bytes)", label);
        return;
    }
    char line[96];
    int pos = 0;
    int show = n > 16 ? 16 : n;
    for (int i = 0; i < show && pos < (int)sizeof(line) - 4; i++) {
        pos += snprintf(line + pos, sizeof(line) - (size_t)pos, "%02X ", buf[i]);
    }
    ESP_LOGW(TAG, "%s (%d B): %s%s", label, n, line, n > 16 ? "..." : "");
}

static esp_err_t modbus_read_holding(uint8_t slave, uint16_t start_reg, uint16_t count, uint16_t *out)
{
    if (out == NULL || count == 0 || count > 16) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t req[8];
    req[0] = slave;
    req[1] = MODBUS_FC_READ_HOLDING;
    req[2] = (uint8_t)(start_reg >> 8);
    req[3] = (uint8_t)(start_reg & 0xFF);
    req[4] = (uint8_t)(count >> 8);
    req[5] = (uint8_t)(count & 0xFF);
    uint16_t crc = modbus_crc16(req, 6);
    req[6] = (uint8_t)(crc & 0xFF);
    req[7] = (uint8_t)(crc >> 8);

    uart_flush_input(s_uart);
    int written = uart_write_bytes(s_uart, (const char *)req, sizeof(req));
    /* RS485 half-duplex mode asserts RTS(DE) during TX and releases after last bit */
    uart_wait_tx_done(s_uart, pdMS_TO_TICKS(200));
    vTaskDelay(pdMS_TO_TICKS(20)); /* probe turnaround */

    if (written != (int)sizeof(req)) {
        return ESP_FAIL;
    }

    const int expect = 5 + (int)count * 2;
    uint8_t resp[64];
    int got = uart_read_bytes(s_uart, resp, expect, pdMS_TO_TICKS(RX_TIMEOUT_MS));
    if (got < expect) {
        if (s_fail_log_countdown <= 0) {
            ESP_LOGW(TAG, "No/short reply slave=%u reg=0x%04X got=%d expect=%d baud=%lu",
                     slave, start_reg, got, expect, (unsigned long)s_baud);
            log_hex("RX", resp, got);
            s_fail_log_countdown = 8;
        } else {
            s_fail_log_countdown--;
        }
        return ESP_ERR_TIMEOUT;
    }

    if (resp[0] != slave || resp[1] != MODBUS_FC_READ_HOLDING) {
        ESP_LOGW(TAG, "Bad header %02X %02X", resp[0], resp[1]);
        log_hex("RX", resp, got);
        return ESP_ERR_INVALID_RESPONSE;
    }
    if (resp[2] != (uint8_t)(count * 2)) {
        return ESP_ERR_INVALID_SIZE;
    }

    uint16_t rx_crc = (uint16_t)resp[expect - 2] | ((uint16_t)resp[expect - 1] << 8);
    uint16_t calc = modbus_crc16(resp, (size_t)expect - 2);
    if (rx_crc != calc) {
        ESP_LOGW(TAG, "CRC mismatch got=%04X calc=%04X", rx_crc, calc);
        log_hex("RX", resp, got);
        return ESP_ERR_INVALID_CRC;
    }

    for (uint16_t i = 0; i < count; i++) {
        out[i] = ((uint16_t)resp[3 + i * 2] << 8) | resp[4 + i * 2];
    }
    return ESP_OK;
}

static float decode_temp_c(uint16_t raw)
{
    if (raw & 0x8000) {
        return -((float)((~raw + 1) & 0xFFFF) / 10.0f);
    }
    return (float)raw / 10.0f;
}

static esp_err_t read_map_jxct(uint8_t slave, rs485_npk_sample_t *out)
{
    uint16_t ph_raw = 0;
    uint16_t mt[2] = {0};
    uint16_t ec = 0;
    uint16_t npk[3] = {0};

    esp_err_t err = modbus_read_holding(slave, REG_PH_JXCT, 1, &ph_raw);
    if (err != ESP_OK) {
        return err;
    }
    err = modbus_read_holding(slave, REG_MOIST_JXCT, 2, mt);
    if (err != ESP_OK) {
        return err;
    }
    err = modbus_read_holding(slave, REG_EC_JXCT, 1, &ec);
    if (err != ESP_OK) {
        return err;
    }
    err = modbus_read_holding(slave, REG_N_JXCT, 3, npk);
    if (err != ESP_OK) {
        return err;
    }

    out->ph = ph_raw / 100.0f;
    out->moisture_pct = mt[0] / 10.0f;
    out->temp_c = decode_temp_c(mt[1]);
    out->ec_us_cm = (float)ec;
    out->nitrogen = (float)npk[0];
    out->phosphorus = (float)npk[1];
    out->potassium = (float)npk[2];
    return ESP_OK;
}

static esp_err_t read_map_sequential(uint8_t slave, rs485_npk_sample_t *out)
{
    uint16_t regs[7];
    esp_err_t err = modbus_read_holding(slave, REG_SEQ_BASE, 7, regs);
    if (err != ESP_OK) {
        return err;
    }

    out->moisture_pct = regs[0] / 10.0f;
    out->temp_c = decode_temp_c(regs[1]);
    out->ec_us_cm = (float)regs[2];
    out->ph = regs[3] / 10.0f;
    out->nitrogen = (float)regs[4];
    out->phosphorus = (float)regs[5];
    out->potassium = (float)regs[6];
    return ESP_OK;
}

static esp_err_t uart_setup(uart_port_t uart,
                            gpio_num_t tx_pin,
                            gpio_num_t rx_pin,
                            gpio_num_t de_re_pin,
                            uint32_t baud)
{
    uart_config_t cfg = {
        .baud_rate = (int)baud,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    esp_err_t err = uart_driver_install(uart, 1024, 1024, 0, NULL, 0);
    if (err == ESP_ERR_INVALID_STATE) {
        uart_driver_delete(uart);
        err = uart_driver_install(uart, 1024, 1024, 0, NULL, 0);
    }
    if (err != ESP_OK) {
        return err;
    }

    err = uart_param_config(uart, &cfg);
    if (err != ESP_OK) {
        return err;
    }

    /* RTS pin drives MAX485 DE+RE in half-duplex mode */
    err = uart_set_pin(uart, tx_pin, rx_pin, de_re_pin, UART_PIN_NO_CHANGE);
    if (err != ESP_OK) {
        return err;
    }

    err = uart_set_mode(uart, UART_MODE_RS485_HALF_DUPLEX);
    if (err != ESP_OK) {
        return err;
    }

    s_baud = baud;
    return ESP_OK;
}

esp_err_t rs485_npk_init(uart_port_t uart,
                         gpio_num_t tx_pin,
                         gpio_num_t rx_pin,
                         gpio_num_t de_re_pin,
                         uint32_t baud)
{
    s_uart = uart;
    s_ready = false;
    s_map = -1;
    s_slave = 0x01;
    s_fail_log_countdown = 0;

    esp_err_t err = uart_setup(uart, tx_pin, rx_pin, de_re_pin, baud);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "UART setup failed: %s", esp_err_to_name(err));
        return err;
    }

    s_ready = true;
    ESP_LOGI(TAG, "RS485 half-duplex UART%d TX=%d RX=%d DE/RTS=%d baud=%lu",
             (int)uart, (int)tx_pin, (int)rx_pin, (int)de_re_pin, (unsigned long)baud);
    ESP_LOGI(TAG, "Wiring: DI<-TX2 DI, RO->RX2, DE+RE<-D18, A/B<-Yellow/Blue, probe 5V+GND");
    return ESP_OK;
}

static esp_err_t try_maps(uint8_t slave, rs485_npk_sample_t *out)
{
    if (read_map_sequential(slave, out) == ESP_OK) {
        s_map = 1;
        s_slave = slave;
        ESP_LOGI(TAG, "OK sequential slave=%u baud=%lu", slave, (unsigned long)s_baud);
        return ESP_OK;
    }
    vTaskDelay(pdMS_TO_TICKS(100));
    if (read_map_jxct(slave, out) == ESP_OK) {
        s_map = 0;
        s_slave = slave;
        ESP_LOGI(TAG, "OK JXCT slave=%u baud=%lu", slave, (unsigned long)s_baud);
        return ESP_OK;
    }
    return ESP_ERR_NOT_FOUND;
}

esp_err_t rs485_npk_read(rs485_npk_sample_t *out)
{
    if (out == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!s_ready) {
        return ESP_ERR_INVALID_STATE;
    }

    memset(out, 0, sizeof(*out));

    if (s_map == 0) {
        return read_map_jxct(s_slave, out);
    }
    if (s_map == 1) {
        return read_map_sequential(s_slave, out);
    }

    static const uint8_t slaves[] = {1, 2, 3};
    static const uint32_t bauds[] = {9600, 4800};

    for (size_t b = 0; b < sizeof(bauds) / sizeof(bauds[0]); b++) {
        if (bauds[b] != s_baud) {
            uart_set_baudrate(s_uart, bauds[b]);
            s_baud = bauds[b];
            ESP_LOGI(TAG, "Trying baud %lu", (unsigned long)s_baud);
            vTaskDelay(pdMS_TO_TICKS(50));
        }
        for (size_t i = 0; i < sizeof(slaves); i++) {
            if (try_maps(slaves[i], out) == ESP_OK) {
                return ESP_OK;
            }
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }

    /* Restore default baud for next cycle */
    uart_set_baudrate(s_uart, 9600);
    s_baud = 9600;
    return ESP_ERR_NOT_FOUND;
}
