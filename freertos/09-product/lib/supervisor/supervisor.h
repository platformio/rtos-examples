/* Feeds the watchdog only while every task shows signs of life. */
#pragma once

#include <stdint.h>

/* Returns the number of the task for supervisor_alive(). */
int supervisor_add(const char *name, uint32_t longest_pause_ms);
void supervisor_alive(int task);

/* After the last supervisor_add(). Prints why the chip was restarted, if we know it. */
void supervisor_start(void);
