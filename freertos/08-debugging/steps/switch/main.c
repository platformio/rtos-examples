/* Two tasks of the same priority call taskYIELD() in turns. How long does one change take?
 * Only a real board can answer: the simulator does not know the speed of the chip. */
#include <stdio.h>

#include "board.h"
#include "rtos.h"

#define CHANGES 100000

static TaskHandle_t partner;

static void partner_task(void *arg)
{
    (void) arg;

    for (;;) {
        taskYIELD();
    }
}

static void measure_task(void *arg)
{
    char text[60];

    (void) arg;

    for (;;) {
        uint32_t start = board_counter();

        for (uint32_t i = 0; i < CHANGES / 2; i++) {
            taskYIELD(); /* to the partner and back: two changes */
        }
        snprintf(text, sizeof(text), "one change of the task takes %lu ns",
                 (unsigned long) ((board_counter() - start) / (CHANGES / 1000) /
                                  board_counter_mhz()));
        board_print(text);
        vTaskSuspend(partner);
        vTaskDelay(pdMS_TO_TICKS(1000));
        vTaskResume(partner);
    }
}

void app_main(void)
{
    board_init();
    board_counter_start();
    xTaskCreate(partner_task, "partner", STACK_BYTES(2048), NULL, 5, &partner);
    xTaskCreate(measure_task, "measure", STACK_BYTES(3072), NULL, 5, NULL);
}
