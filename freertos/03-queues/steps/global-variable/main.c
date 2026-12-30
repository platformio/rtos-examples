#include <stdio.h>

#include "board.h"
#include "room_monitor.h"
#include "rtos.h"

static volatile uint32_t latest_number;
static volatile int32_t latest_temperature;

static void sensor_task(void *arg)
{
    uint32_t number = 0;

    (void) arg;

    for (;;) {
        for (int i = 0; i < 8; i++) {
            latest_temperature = room_sensor_read(number);
            latest_number = ++number;
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        vTaskDelay(pdMS_TO_TICKS(1920));
    }
}

static void report_task(void *arg)
{
    uint32_t reported = 0;
    char text[40];

    (void) arg;

    for (;;) {
        if (latest_number != reported) {
            reported = latest_number;
            snprintf(text, sizeof(text), "reading %lu: %ld.%ld C", (unsigned long) reported,
                     (long) (latest_temperature / 10), (long) (latest_temperature % 10));
            board_print(text);
            vTaskDelay(pdMS_TO_TICKS(150)); /* the slow radio */
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void app_main(void)
{
    board_init();
    xTaskCreate(sensor_task, "sensor", STACK_BYTES(3072), NULL, 2, NULL);
    xTaskCreate(report_task, "report", STACK_BYTES(3072), NULL, 1, NULL);
}
