#include <stdio.h>

#include "board.h"
#include "room_monitor.h"
#include "rtos.h"

static TaskHandle_t heartbeat;
static TaskHandle_t report;

static void heartbeat_task(void *arg)
{
    (void) arg;

    for (;;) {
        board_led_toggle();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void report_task(void *arg)
{
    room_monitor_t monitor = {0};
    uint32_t reading = 0;

    (void) arg;

    for (;;) {
        char text[200];
        int32_t t = room_monitor_update(&monitor, room_sensor_read(reading++));

        snprintf(text, sizeof(text), "temperature %ld.%ld C", (long) (t / 10), (long) (t % 10));
        board_print(text);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

static void print_unused(TaskHandle_t task)
{
    unsigned long bytes = uxTaskGetStackHighWaterMark(task) * sizeof(StackType_t);
    char text[60];

    snprintf(text, sizeof(text), "%s: %lu bytes of the stack never used", pcTaskGetName(task),
             bytes);
    board_print(text);
}

static void memory_task(void *arg)
{
    char text[60];

    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(5000));
        print_unused(heartbeat);
        print_unused(report);
        snprintf(text, sizeof(text), "heap: %lu bytes free",
                 (unsigned long) xPortGetFreeHeapSize());
        board_print(text);
    }
}

#ifndef ESP_PLATFORM
/* FreeRTOS calls this function when a stack is full. ESP-IDF brings its own. */
void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void) task;
    board_stop("stack overflow", name);
}
#endif

void app_main(void)
{
    board_init();
    xTaskCreate(heartbeat_task, "heartbeat", STACK_BYTES(2048), NULL, 1, &heartbeat);
    xTaskCreate(report_task, "report", STACK_BYTES(REPORT_STACK), NULL, 1, &report);
    xTaskCreate(memory_task, "memory", STACK_BYTES(3072), NULL, 1, NULL);
}
