/* One task looks at the states of another one, stops it for a while, and deletes itself */
#include <stdio.h>

#include "board.h"
#include "rtos.h"

static TaskHandle_t heartbeat;

static void print_state(void)
{
    static const char *const names[] = {"Running", "Ready", "Blocked", "Suspended", "Deleted"};
    char text[40];

    snprintf(text, sizeof(text), "the heartbeat task is %s", names[eTaskGetState(heartbeat)]);
    board_print(text);
}

static void heartbeat_task(void *arg)
{
    (void) arg;

    for (;;) {
        board_print("heartbeat");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void visitor_task(void *arg)
{
    (void) arg;

    print_state();
    vTaskDelay(pdMS_TO_TICKS(1200));
    print_state();

    vTaskSuspend(heartbeat);
    print_state();
    vTaskDelay(pdMS_TO_TICKS(2000));

    vTaskResume(heartbeat);
    print_state();
    board_print("the visitor leaves");
    vTaskDelete(NULL); /* NULL is the task itself */
}

void app_main(void)
{
    board_init();
    xTaskCreate(heartbeat_task, "heartbeat", STACK_BYTES(3072), NULL, 1, &heartbeat);
    xTaskCreate(visitor_task, "visitor", STACK_BYTES(3072), NULL, 2, NULL);
}
