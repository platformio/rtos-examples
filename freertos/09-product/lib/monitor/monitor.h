/* The device: reads a sensor and reports. It does not know which sensor and which output. */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifndef MONITOR_PERIOD_MS
#define MONITOR_PERIOD_MS 100
#endif

typedef struct {
    int32_t (*read)(void);                                  /* tenths of a degree */
    void (*report)(int32_t temperature, bool alarm);        /* only when the alarm changes */
    void (*alive)(void);                                    /* once in each round */
} monitor_config_t;

/* Creates the tasks. The configuration must stay in memory. */
void monitor_start(const monitor_config_t *config);
