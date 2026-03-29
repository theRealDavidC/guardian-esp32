#include "ldr.h"
#include "config.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"

static const char                   *TAG        = "ldr";
static adc_oneshot_unit_handle_t     s_adc_hdl;

esp_err_t ldr_init(void)
{
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = CFG_LDR_ADC_UNIT,
    };
    esp_err_t ret = adc_oneshot_new_unit(&unit_cfg, &s_adc_hdl);
    if (ret != ESP_OK) return ret;

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten    = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_12,
    };
    return adc_oneshot_config_channel(s_adc_hdl, CFG_LDR_ADC_CHANNEL, &chan_cfg);
}

int ldr_read_raw(void)
{
    int raw = 0;
    esp_err_t ret = adc_oneshot_read(s_adc_hdl, CFG_LDR_ADC_CHANNEL, &raw);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "ADC read error: %s", esp_err_to_name(ret));
        return -1;
    }
    return raw;
}

bool ldr_is_night(void)
{
    return ldr_read_raw() >= CFG_NIGHT_THRESHOLD;
}
