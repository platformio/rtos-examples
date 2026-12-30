/* The compiler reserves all memory. Nothing can be missing at run time. */
#include "board.h"
#include "rtos.h"

static StackType_t heartbeat_stack[STACK_BYTES(1024)];
static StaticTask_t heartbeat_tcb;

static void heartbeat_task(void *arg)
{
    (void) arg;

    for (;;) {
        board_led_toggle();
        board_print("heartbeat");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void app_main(void)
{
    board_init();
    xTaskCreateStatic(heartbeat_task, "heartbeat", STACK_BYTES(1024), NULL, 1, heartbeat_stack,
                      &heartbeat_tcb);
}
