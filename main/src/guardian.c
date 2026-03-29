#include "guardian.h"
#include "config.h"
#include "pir.h"
#include "ldr.h"
#include "alarm.h"
#include "camera.h"

#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char       *TAG     = "guardian";
static guardian_state_t  s_state = GUARDIAN_STATE_STANDBY;

static void led_set(bool on)
{
    gpio_set_level(CFG_LED_GPIO, on ? 1 : 0);
}

static int64_t ms_now(void)
{
    return esp_timer_get_time() / 1000LL;
}

static void guardian_task(void *arg)
{
    int64_t state_ts = ms_now();

    for (;;) {
        const bool    is_night  = ldr_is_night();
        const bool    has_motion = pir_motion_detected();
        const int64_t t         = ms_now();

        switch (s_state) {

            case GUARDIAN_STATE_STANDBY:
                if (is_night) {
                    s_state  = GUARDIAN_STATE_ARMED;
                    state_ts = t;
                    led_set(true);
                    ESP_LOGI(TAG, "ARMED — night detected");
                }
                break;

            case GUARDIAN_STATE_ARMED:
                if (!is_night) {
                    s_state = GUARDIAN_STATE_STANDBY;
                    led_set(false);
                    ESP_LOGI(TAG, "STANDBY — daylight restored");
                    break;
                }
                if (has_motion) {
                    s_state  = GUARDIAN_STATE_DETECTED;
                    state_ts = t;
                    alarm_start();
                    camera_capture();
                    ESP_LOGW(TAG, "INTRUDER DETECTED — alarm triggered");
                }
                break;

            case GUARDIAN_STATE_DETECTED:
                if (t - state_ts >= CFG_ALARM_MS) {
                    alarm_stop();
                    s_state  = GUARDIAN_STATE_COOLDOWN;
                    state_ts = t;
                    ESP_LOGI(TAG, "COOLDOWN — alarm ended");
                }
                break;

            case GUARDIAN_STATE_COOLDOWN:
                if (t - state_ts >= CFG_COOLDOWN_MS) {
                    s_state  = is_night ? GUARDIAN_STATE_ARMED : GUARDIAN_STATE_STANDBY;
                    state_ts = t;
                    led_set(is_night);
                    ESP_LOGI(TAG, "COOLDOWN done — %s",
                             is_night ? "re-armed" : "standby (daylight)");
                }
                break;
        }

        vTaskDelay(pdMS_TO_TICKS(CFG_POLL_MS));
    }
}

esp_err_t guardian_init(void)
{
    gpio_config_t led_cfg = {
        .pin_bit_mask = (1ULL << CFG_LED_GPIO),
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };

    esp_err_t ret;

    ret = gpio_config(&led_cfg);
    if (ret != ESP_OK) return ret;

    ret = pir_init();
    if (ret != ESP_OK) return ret;

    ret = ldr_init();
    if (ret != ESP_OK) return ret;

    ret = alarm_init();
    if (ret != ESP_OK) return ret;

    ret = camera_init();
    if (ret != ESP_OK) return ret;

    led_set(false);
    return ESP_OK;
}

void guardian_start(void)
{
    xTaskCreate(guardian_task, "guardian", 4096, NULL, 5, NULL);
    ESP_LOGI(TAG, "Guardian task running");
}

guardian_state_t guardian_get_state(void)
{
    return s_state;
}
