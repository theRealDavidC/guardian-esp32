#ifndef GUARDIAN_CONFIG_H
#define GUARDIAN_CONFIG_H

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"

// GPIO assignments 
#define CFG_PIR_GPIO            GPIO_NUM_27
#define CFG_LDR_ADC_UNIT        ADC_UNIT_1
#define CFG_LDR_ADC_CHANNEL     ADC_CHANNEL_6   // GPIO 34
#define CFG_BUZZER_GPIO         GPIO_NUM_26
#define CFG_LED_GPIO            GPIO_NUM_2

// Light detection 
/* ADC 12-bit range: 0 = bright, 4095 = dark.
   Wiring: 3.3V -> 10kΩ -> GPIO34 -> LDR -> GND  (pull-up topology) */
#define CFG_NIGHT_THRESHOLD     2048

// (milliseconds)
#define CFG_POLL_MS             200
#define CFG_ALARM_MS            15000
#define CFG_COOLDOWN_MS         30000

// (LEDC PWM buzzer)
#define CFG_BUZZER_LEDC_TIMER       LEDC_TIMER_0
#define CFG_BUZZER_LEDC_CHANNEL     LEDC_CHANNEL_0
#define CFG_BUZZER_RESOLUTION       LEDC_TIMER_13_BIT
#define CFG_BUZZER_DUTY             4096        /* 50% of 2^13 = 8192 */
#define CFG_SIREN_LOW_HZ            800
#define CFG_SIREN_HIGH_HZ           2400
#define CFG_SIREN_STEP_MS           300

// Camera (AI-Thinker ESP32-CAM) 
/* Uncomment the line below to enable camera support.
   Also uncomment esp_camera in main/CMakeLists.txt REQUIRES list.
   NOTE: camera pins overlap with CFG_PIR_GPIO / CFG_BUZZER_GPIO.
         When camera is enabled, reassign PIR and buzzer to free GPIOs. */
/* #define CFG_CAMERA_ENABLED */

#ifdef CFG_CAMERA_ENABLED
#define CFG_CAM_PWDN_GPIO       32
#define CFG_CAM_RESET_GPIO      -1
#define CFG_CAM_XCLK_GPIO        0
#define CFG_CAM_SIOD_GPIO       26
#define CFG_CAM_SIOC_GPIO       27
#define CFG_CAM_D7_GPIO         35
#define CFG_CAM_D6_GPIO         34
#define CFG_CAM_D5_GPIO         39
#define CFG_CAM_D4_GPIO         36
#define CFG_CAM_D3_GPIO         21
#define CFG_CAM_D2_GPIO         19
#define CFG_CAM_D1_GPIO         18
#define CFG_CAM_D0_GPIO          5
#define CFG_CAM_VSYNC_GPIO      25
#define CFG_CAM_HREF_GPIO       23
#define CFG_CAM_PCLK_GPIO       22
#endif

#endif
