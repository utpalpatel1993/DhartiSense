#include "soil_moisture.h"

#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"

static const char *TAG = "soil_moisture";

static adc_oneshot_unit_handle_t s_adc = NULL;
static adc1_channel_t s_ch1 = SOIL_MOISTURE_CH_DISABLED;
static adc1_channel_t s_ch2 = SOIL_MOISTURE_CH_DISABLED;
static bool s_ch2_enabled = false;
static adc_atten_t s_atten = ADC_ATTEN_DB_12;

esp_err_t soil_moisture_set_atten(adc_atten_t atten)
{
    s_atten = atten;
    return ESP_OK;
}

esp_err_t soil_moisture_init(adc1_channel_t ch1, adc1_channel_t ch2)
{
    if (ch1 == SOIL_MOISTURE_CH_DISABLED) {
        return ESP_ERR_INVALID_ARG;
    }

    s_ch1 = ch1;
    s_ch2 = ch2;
    s_ch2_enabled = (ch2 != SOIL_MOISTURE_CH_DISABLED);

    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };

    esp_err_t err = adc_oneshot_new_unit(&unit_cfg, &s_adc);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "ADC unit init failed: %s", esp_err_to_name(err));
        return err;
    }

    adc_oneshot_chan_cfg_t chan_cfg = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = s_atten,
    };

    err = adc_oneshot_config_channel(s_adc, s_ch1, &chan_cfg);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "ADC ch%d config failed: %s", s_ch1, esp_err_to_name(err));
        return err;
    }

    if (s_ch2_enabled) {
        err = adc_oneshot_config_channel(s_adc, s_ch2, &chan_cfg);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "ADC ch%d config failed: %s", s_ch2, esp_err_to_name(err));
            return err;
        }
    }

    if (s_ch2_enabled) {
        ESP_LOGI(TAG, "ADC1 ch%d + ch%d configured", s_ch1, s_ch2);
    } else {
        ESP_LOGI(TAG, "ADC1 ch%d configured", s_ch1);
    }

    return ESP_OK;
}

esp_err_t soil_moisture_read_raw(int *raw1, int *raw2)
{
    if (raw1 == NULL || raw2 == NULL || s_adc == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t err = adc_oneshot_read(s_adc, s_ch1, raw1);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Read ch%d failed: %s", s_ch1, esp_err_to_name(err));
        return err;
    }

    if (s_ch2_enabled) {
        err = adc_oneshot_read(s_adc, s_ch2, raw2);
        if (err != ESP_OK) {
            ESP_LOGW(TAG, "Read ch%d failed: %s", s_ch2, esp_err_to_name(err));
            return err;
        }
    } else {
        *raw2 = -1;
    }

    return ESP_OK;
}

esp_err_t soil_moisture_raw_to_percent(int raw, int dry_raw, int wet_raw, float *percent)
{
    if (percent == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (dry_raw == wet_raw) {
        return ESP_ERR_INVALID_ARG;
    }

    float pct = 100.0f * (float)(dry_raw - raw) / (float)(dry_raw - wet_raw);
    if (pct < 0.0f) {
        pct = 0.0f;
    }
    if (pct > 100.0f) {
        pct = 100.0f;
    }
    *percent = pct;
    return ESP_OK;
}
