#ifndef GUARDIAN_CAMERA_H
#define GUARDIAN_CAMERA_H

#include "esp_err.h"

esp_err_t   camera_init(void);
esp_err_t   camera_capture(void);

#endif 
