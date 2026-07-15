#pragma once

#include "esp_err.h"
#include "hal/adc_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* adc1_channel_t alias for ESP-IDF v5.x ADC1 channels */
typedef adc_channel_t adc1_channel_t;

/* Sentinel — ADC_CHANNEL_MAX is not available on all IDF 5.x targets */
#define SOIL_MOISTURE_CH_DISABLED ((adc_channel_t)0xFF)

esp_err_t soil_moisture_init(adc1_channel_t ch1, adc1_channel_t ch2);
esp_err_t soil_moisture_set_atten(adc_atten_t atten);
esp_err_t soil_moisture_read_raw(int *raw1, int *raw2);
esp_err_t soil_moisture_raw_to_percent(int raw, int dry_raw, int wet_raw, float *percent);

#ifdef __cplusplus
}
#endif
