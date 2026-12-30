/* Tells the kernel how to measure the time of each task. platformio.ini puts this header in front
 * of every file, so the library does not have to be changed. ESP-IDF has its own setting. */
#ifndef __ASSEMBLER__
#pragma once

#include <stdint.h>

void board_counter_start(void);
uint32_t board_counter(void);

#define configGENERATE_RUN_TIME_STATS 1
#define portCONFIGURE_TIMER_FOR_RUN_TIME_STATS() board_counter_start()
#define portGET_RUN_TIME_COUNTER_VALUE() board_counter()

#endif
