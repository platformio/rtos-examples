#include <stdint.h>

#include "board.h"
#include "rtos.h"

#ifndef HEARTBEAT_PRIORITY
#define HEARTBEAT_PRIORITY 1
#endif

static void heartbeat_task(void *arg)
{
    (void) arg;

    for (;;) {
        board_led_toggle();
        board_print("heartbeat");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void door_task(void *arg)
{
    uint32_t next_report = 1000;

    (void) arg;

    for (;;) {
        if (board_millis() >= next_report) {
            next_report += 1000;
            board_print("door closed");
        }
#ifdef DOOR_WAIT_MS
        vTaskDelay(pdMS_TO_TICKS(DOOR_WAIT_MS));
#endif
    }
}

void app_main(void)
{
    board_init();
    xTaskCreate(heartbeat_task, "heartbeat", STACK_BYTES(3072), NULL, HEARTBEAT_PRIORITY, NULL);
    xTaskCreate(door_task, "door", STACK_BYTES(3072), NULL, DOOR_PRIORITY, NULL);
}
