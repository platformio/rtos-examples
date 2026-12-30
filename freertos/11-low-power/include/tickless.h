/* Switches the tick off while no task has work to do, and counts how often the chip wakes up.
 * platformio.ini puts this header in front of every file, also of those of the kernel. */
#ifndef __ASSEMBLER__
#pragma once

#include <stdint.h>

extern volatile unsigned long wake_ups;
extern volatile uint32_t uwTick; /* the clock of the STM32 HAL */

#define configUSE_TICKLESS_IDLE 1
#define configPOST_SLEEP_PROCESSING(ticks) (wake_ups++)

/* The kernel corrects its own clock after a sleep. Correct the clock of the HAL too. */
#define traceINCREASE_TICK_COUNT(ticks) (uwTick += (ticks))

#endif
