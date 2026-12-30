/* A one-shot timer: each press starts the three seconds again */
#include "board.h"
#include "rtos.h"

static TimerHandle_t light_timer;

static void light_off(TimerHandle_t timer)
{
    (void) timer;

    board_print("light off");
}

static void people_task(void *arg)
{
    static const uint16_t pauses_ms[] = {1000, 2000, 2000, 5000};

    (void) arg;

    for (uint32_t i = 0;; i = (i + 1) % 4) {
        vTaskDelay(pdMS_TO_TICKS(pauses_ms[i]));
        board_print("somebody comes, light on");
        xTimerReset(light_timer, portMAX_DELAY);
    }
}

void app_main(void)
{
    board_init();
    /* pdFALSE: once, not again and again */
    light_timer = xTimerCreate("light", pdMS_TO_TICKS(3000), pdFALSE, NULL, light_off);
    configASSERT(light_timer != NULL);
    xTaskCreate(people_task, "people", STACK_BYTES(2048), NULL, 1, NULL);
}
