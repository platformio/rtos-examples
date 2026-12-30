/* The room monitor: plain C, the same on every chip and with every RTOS. */
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Temperatures are in tenths of a degree: 215 is 21.5 C. */
typedef struct {
    int32_t sum; /* the smoothed temperature, times 4 */
    uint32_t readings;
} room_monitor_t;

/* A made-up sensor: a room that gets slowly warmer, with some noise. */
int32_t room_sensor_read(uint32_t reading);

/* Takes a new reading and returns the smoothed temperature. */
int32_t room_monitor_update(room_monitor_t *monitor, int32_t temperature);

#ifdef __cplusplus
}
#endif
