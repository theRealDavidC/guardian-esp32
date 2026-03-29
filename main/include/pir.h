#ifndef GUARDIAN_PIR_H
#define GUARDIAN_PIR_H

#include <stdbool.h>
#include "esp_err.h"

esp_err_t   pir_init(void);
bool        pir_motion_detected(void);

#endif
