/* A heartbeat with 20 ms of work in each round */
#include "board.h"
#include "rtos.h"

static void work_ms(uint32_t ms)
{
    uint32_t start = board_millis();

    while (board_millis() - start < ms) {
    }
}

static void heartbeat_task(void *arg)
{
    TickType_t last = xTaskGetTickCount();

    (void) arg;

    for (;;) {
        board_print("heartbeat");
        work_ms(20);
#ifdef DELAY_UNTIL
        vTaskDelayUntil(&last, pdMS_TO_TICKS(500));
#else
        (void) last;
        vTaskDelay(pdMS_TO_TICKS(500));
#endif
    }
}

void app_main(void)
{
    board_init();
    xTaskCreate(heartbeat_task, "heartbeat", STACK_BYTES(3072), NULL, 1, NULL);
}
