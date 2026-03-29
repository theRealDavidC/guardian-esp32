#include "freertos/FreeRTOS.h"
#include "esp_log.h"
#include "guardian.h"

static const char *TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "Guardian Security System — booting");

    ESP_ERROR_CHECK(guardian_init());
    guardian_start();
}
