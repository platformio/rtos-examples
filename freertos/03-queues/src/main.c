#include <stdio.h>

#include "board.h"
#include "readings.h"
#include "room_monitor.h"
#include "rtos.h"

#ifndef RADIO_MS
#define RADIO_MS 150
#endif

static volatile uint32_t lost;

static void sensor_task(void *arg)
{
    uint32_t number = 0;

    (void) arg;

    for (;;) {
        for (int i = 0; i < 8; i++) {
            reading_t reading = {.temperature = room_sensor_read(number), .number = number + 1};

            number++;
            if (!readings_send(&reading)) {
                lost++;
            }
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        vTaskDelay(pdMS_TO_TICKS(1920));
    }
}

static void report_task(void *arg)
{
    reading_t reading;
    char text[60];

    (void) arg;

    for (;;) {
        readings_receive(&reading);
        snprintf(text, sizeof(text), "reading %lu: %ld.%ld C, %lu lost",
                 (unsigned long) reading.number, (long) (reading.temperature / 10),
                 (long) (reading.temperature % 10), (unsigned long) lost);
        board_print(text);
        vTaskDelay(pdMS_TO_TICKS(RADIO_MS)); /* the slow radio */
    }
}

void app_main(void)
{
    board_init();
    readings_init();
    xTaskCreate(sensor_task, "sensor", STACK_BYTES(3072), NULL, 2, NULL);
    xTaskCreate(report_task, "report", STACK_BYTES(3072), NULL, 1, NULL);
}
