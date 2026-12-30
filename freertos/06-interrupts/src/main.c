#include <stdio.h>

#include "board.h"
#include "rtos.h"

static TaskHandle_t door;

/* This function runs in the interrupt, not in a task */
static void button_pressed(void)
{
    BaseType_t door_is_next = pdFALSE;

    vTaskNotifyGiveFromISR(door, &door_is_next);
    portYIELD_FROM_ISR(door_is_next);
}

static void door_task(void *arg)
{
    char text[40];

    (void) arg;

    for (;;) {
        uint32_t presses = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        snprintf(text, sizeof(text), "door opens, %lu press(es)", (unsigned long) presses);
        board_print(text);
        vTaskDelay(pdMS_TO_TICKS(1000)); /* the motor of the door */
        board_print("door closes");
    }
}

#ifdef FINGER_TASK
/* The simulator has no finger: press the button by software */
static void finger_task(void *arg)
{
    static const uint16_t pauses_ms[] = {500, 2000, 200, 200, 2000};

    (void) arg;

    for (uint32_t i = 0;; i = (i + 1) % 5) {
        vTaskDelay(pdMS_TO_TICKS(pauses_ms[i]));
        board_button_press();
    }
}
#endif

void app_main(void)
{
    board_init();
    xTaskCreate(door_task, "door", STACK_BYTES(3072), NULL, 2, &door);
#ifdef FINGER_TASK
    xTaskCreate(finger_task, "finger", STACK_BYTES(1024), NULL, 1, NULL);
#endif
    board_button_init(button_pressed); /* after the task: the interrupt needs its handle */
}
