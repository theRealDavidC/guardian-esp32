#include "camera.h"
#include "config.h"
#include "esp_log.h"

static const char *TAG = "camera";

#ifdef CFG_CAMERA_ENABLED

#include "esp_camera.h"

esp_err_t camera_init(void)
{
    camera_config_t cfg = {
        .pin_pwdn       = CFG_CAM_PWDN_GPIO,
        .pin_reset      = CFG_CAM_RESET_GPIO,
        .pin_xclk       = CFG_CAM_XCLK_GPIO,
        .pin_sccb_sda   = CFG_CAM_SIOD_GPIO,
        .pin_sccb_scl   = CFG_CAM_SIOC_GPIO,
        .pin_d7         = CFG_CAM_D7_GPIO,
        .pin_d6         = CFG_CAM_D6_GPIO,
        .pin_d5         = CFG_CAM_D5_GPIO,
        .pin_d4         = CFG_CAM_D4_GPIO,
        .pin_d3         = CFG_CAM_D3_GPIO,
        .pin_d2         = CFG_CAM_D2_GPIO,
        .pin_d1         = CFG_CAM_D1_GPIO,
        .pin_d0         = CFG_CAM_D0_GPIO,
        .pin_vsync      = CFG_CAM_VSYNC_GPIO,
        .pin_href       = CFG_CAM_HREF_GPIO,
        .pin_pclk       = CFG_CAM_PCLK_GPIO,
        .xclk_freq_hz   = 20000000,
        .ledc_timer     = LEDC_TIMER_1,
        .ledc_channel   = LEDC_CHANNEL_1,
        .pixel_format   = PIXFORMAT_JPEG,
        .frame_size     = FRAMESIZE_VGA,
        .jpeg_quality   = 12,
        .fb_count       = 1,
        .grab_mode      = CAMERA_GRAB_WHEN_EMPTY,
    };

    esp_err_t ret = esp_camera_init(&cfg);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Camera init failed: %s", esp_err_to_name(ret));
    }
    return ret;
}

esp_err_t camera_capture(void)
{
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) {
        ESP_LOGE(TAG, "Frame capture failed");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Frame captured — %zu bytes, %dx%d",
             fb->len, fb->width, fb->height);

    /*
     * Extend here to:
     *   - Save to SD card via SDMMC / SPI
     *   - Upload via HTTP POST to a server
     *   - Stream via MJPEG over WiFi
     */

    esp_camera_fb_return(fb);
    return ESP_OK;
}

#else

esp_err_t camera_init(void)
{
    ESP_LOGI(TAG, "Camera disabled — skipping init");
    return ESP_OK;
}

esp_err_t camera_capture(void)
{
    return ESP_OK;
}

#endif 
