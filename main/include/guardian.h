#ifndef GUARDIAN_H
#define GUARDIAN_H

#include "esp_err.h"

typedef enum {
    GUARDIAN_STATE_STANDBY,     /* Daytime — system idle          */
    GUARDIAN_STATE_ARMED,       /* Nighttime — monitoring motion  */
    GUARDIAN_STATE_DETECTED,    /* Intruder detected, alarm on    */
    GUARDIAN_STATE_COOLDOWN,    /* Alarm done, waiting to re-arm  */
} guardian_state_t;

esp_err_t           guardian_init(void);
void                guardian_start(void);
guardian_state_t    guardian_get_state(void);

#endif 
