/* Your turn: a third task. It needs more memory: configTOTAL_HEAP_SIZE in platformio.ini. */
#include <stdio.h>

#ifdef ESP_PLATFORM
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#else
#include "FreeRTOS.h"
#include "task.h"
#endif

#include "board.h"
#include "room_monitor.h"

/* xTaskCreate() wants the stack in units of StackType_t: 4 bytes in the original kernel,
 * 1 byte in ESP-IDF. This line is right for both. */
#define STACK_SIZE (3072 / sizeof(StackType_t))

static void heartbeat_task(void *arg)
{
    (void) arg;

    for (;;) {
        board_led_toggle();
        board_print("heartbeat");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void report_task(void *arg)
{
    room_monitor_t monitor = {0};
    uint32_t reading = 0;
    char text[40];

    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(700)); /* the slow sensor */
        int32_t t = room_monitor_update(&monitor, room_sensor_read(reading++));
        snprintf(text, sizeof(text), "temperature %ld.%ld C", (long) (t / 10), (long) (t % 10));
        board_print(text);
        vTaskDelay(pdMS_TO_TICKS(1300));
    }
}

static void door_task(void *arg)
{
    (void) arg;

    for (;;) {
        board_print("door closed");
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

static void create_tasks(void)
{
    /* function, name, stack, argument, priority, handle */
    if (xTaskCreate(heartbeat_task, "heartbeat", STACK_SIZE, NULL, 1, NULL) != pdPASS ||
        xTaskCreate(report_task, "report", STACK_SIZE, NULL, 1, NULL) != pdPASS ||
        xTaskCreate(door_task, "door", STACK_SIZE, NULL, 1, NULL) != pdPASS) {
        board_print("not enough memory for the tasks");
    }
}

#ifdef ESP_PLATFORM
void app_main(void)
{
    board_init();
    create_tasks(); /* FreeRTOS runs already: ESP-IDF started it before app_main() */
}
#else
int main(void)
{
    board_init();
    create_tasks();
    vTaskStartScheduler(); /* starts the tasks and does not return */
}
#endif
