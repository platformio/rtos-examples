/* Decides when the alarm is on. Plain C: no FreeRTOS, no hardware. */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#define ALARM_ON 300  /* 30.0 C */
#define ALARM_OFF 280 /* 28.0 C: lower, so that the alarm does not flicker at the limit */

/* Takes the present state and a new temperature, and returns the new state. */
bool alarm_update(bool on, int32_t temperature);
