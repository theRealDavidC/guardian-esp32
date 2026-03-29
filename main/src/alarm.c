#include "alarm.h"
#include "config.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdatomic.h>

static atomic_bool  s_active    = false;
static TaskHandle_t s_siren_task = NULL;

static void siren_task(void *arg)
{
    const uint32_t freqs[2] = { CFG_SIREN_LOW_HZ, CFG_SIREN_HIGH_HZ };
    int idx = 0;

    while (atomic_load(&s_active)) {
        ledc_set_freq(LEDC_HIGH_SPEED_MODE, CFG_BUZZER_LEDC_TIMER, freqs[idx]);
        idx ^= 1;
        vTaskDelay(pdMS_TO_TICKS(CFG_SIREN_STEP_MS));
    }

    ledc_stop(LEDC_HIGH_SPEED_MODE, CFG_BUZZER_LEDC_CHANNEL, 0);
    s_siren_task = NULL;
    vTaskDelete(NULL);
}

esp_err_t alarm_init(void)
{
    ledc_timer_config_t timer_cfg = {
        .speed_mode      = LEDC_HIGH_SPEED_MODE,
        .duty_resolution = CFG_BUZZER_RESOLUTION,
        .timer_num       = CFG_BUZZER_LEDC_TIMER,
        .freq_hz         = CFG_SIREN_LOW_HZ,
        .clk_cfg         = LEDC_AUTO_CLK,
    };
    esp_err_t ret = ledc_timer_config(&timer_cfg);
    if (ret != ESP_OK) return ret;

    ledc_channel_config_t chan_cfg = {
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .channel    = CFG_BUZZER_LEDC_CHANNEL,
        .timer_sel  = CFG_BUZZER_LEDC_TIMER,
        .gpio_num   = CFG_BUZZER_GPIO,
        .duty       = 0,
        .hpoint     = 0,
    };
    return ledc_channel_config(&chan_cfg);
}

void alarm_start(void)
{
    if (atomic_load(&s_active)) return;

    atomic_store(&s_active, true);
    ledc_set_duty(LEDC_HIGH_SPEED_MODE, CFG_BUZZER_LEDC_CHANNEL, CFG_BUZZER_DUTY);
    ledc_update_duty(LEDC_HIGH_SPEED_MODE, CFG_BUZZER_LEDC_CHANNEL);
    xTaskCreate(siren_task, "siren", 2048, NULL, 6, &s_siren_task);
}

void alarm_stop(void)
{
    atomic_store(&s_active, false);
}

bool alarm_is_active(void)
{
    return atomic_load(&s_active);
}
