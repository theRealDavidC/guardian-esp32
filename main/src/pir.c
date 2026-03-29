#include "pir.h"
#include "config.h"
#include "driver/gpio.h"

esp_err_t pir_init(void)
{
    gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << CFG_PIR_GPIO),
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    return gpio_config(&cfg);
}

bool pir_motion_detected(void)
{
    return gpio_get_level(CFG_PIR_GPIO) == 1;
}
