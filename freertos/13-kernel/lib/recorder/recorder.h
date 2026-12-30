/* Keeps the last events of the scheduler in memory. */
#pragma once

#include <stdint.h>

void recorder_start(void);
void recorder_add(char event, uint32_t task, uint32_t tick);
void recorder_print(void);
