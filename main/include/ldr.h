#ifndef GUARDIAN_LDR_H
#define GUARDIAN_LDR_H

#include <stdbool.h>
#include "esp_err.h"

esp_err_t   ldr_init(void);
int         ldr_read_raw(void);
bool        ldr_is_night(void);

#endif 
