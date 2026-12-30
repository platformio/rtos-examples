/* FreeRTOS on every chip of this course: the right headers, and one place to start. */
#pragma once

#ifdef ESP_PLATFORM
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "freertos/timers.h"
#else
#include "FreeRTOS.h"
#include "event_groups.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
#include "timers.h"
#endif

/* xTaskCreate() wants the stack in units of StackType_t: 4 bytes in the original kernel,
 * 1 byte in ESP-IDF. STACK_BYTES(3072) is 3 KB on both. */
#define STACK_BYTES(bytes) ((bytes) / sizeof(StackType_t))

#ifdef __cplusplus
extern "C" {
#endif

/* Your program starts here, on every chip: create the tasks and return. */
void app_main(void);

#ifdef __cplusplus
}
#endif
