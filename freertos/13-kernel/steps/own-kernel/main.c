/* Needs the changed kernel in ../FreeRTOS-Kernel, see README.md */
#include <stdio.h>

#include "board.h"
#include "rtos.h"

static TaskHandle_t fast;
static TaskHandle_t slow;

static void blink_task(void *arg)
{
    uint32_t period_ms = (uint32_t) (uintptr_t) arg;

    for (;;) {
        board_led_toggle();
        vTaskDelay(pdMS_TO_TICKS(period_ms));
    }
}

static void print_task(void *arg)
{
    char text[60];

    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        snprintf(text, sizeof(text), "fast ran %lu times, slow ran %lu times",
                 (unsigned long) uxTaskGetRunCount(fast), (unsigned long) uxTaskGetRunCount(slow));
        board_print(text);
    }
}

void app_main(void)
{
    board_init();
    xTaskCreate(blink_task, "fast", STACK_BYTES(1024), (void *) 10, 1, &fast);
    xTaskCreate(blink_task, "slow", STACK_BYTES(1024), (void *) 250, 1, &slow);
    xTaskCreate(print_task, "print", STACK_BYTES(2048), NULL, 2, NULL);
}
