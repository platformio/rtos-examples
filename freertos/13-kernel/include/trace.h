/* Two trace macros of FreeRTOS. The kernel calls them at these moments, inside tasks.c. */
#ifndef __ASSEMBLER__
#pragma once

#include <stdint.h>

void recorder_add(char event, uint32_t task, uint32_t tick);

/* a task may run now */
#define traceMOVED_TASK_TO_READY_STATE(pxTCB)                                                      \
    recorder_add('r', (pxTCB)->uxTCBNumber, xTickCount)

/* a task gets the processor */
#define traceTASK_SWITCHED_IN() recorder_add('R', pxCurrentTCB->uxTCBNumber, xTickCount)

#endif
