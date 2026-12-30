#include <stdio.h>

#include "board.h"
#include "rtos.h"

#define PEOPLE 100000

static volatile uint32_t visitors;
static SemaphoreHandle_t lock;
static SemaphoreHandle_t finished;

static void door_task(void *arg)
{
    (void) arg;

    for (uint32_t i = 0; i < PEOPLE; i++) {
#ifdef WITH_LOCK
        xSemaphoreTake(lock, portMAX_DELAY);
#endif
        visitors++;
#ifdef WITH_LOCK
        xSemaphoreGive(lock);
#endif
    }
    xSemaphoreGive(finished);
    vTaskDelete(NULL);
}

static void report_task(void *arg)
{
    char text[60];

    (void) arg;

    for (;;) {
        visitors = 0;
        xTaskCreate(door_task, "door 1", STACK_BYTES(3072), NULL, 1, NULL);
        xTaskCreate(door_task, "door 2", STACK_BYTES(3072), NULL, 1, NULL);

        /* one for each door */
        xSemaphoreTake(finished, portMAX_DELAY);
        xSemaphoreTake(finished, portMAX_DELAY);

        snprintf(text, sizeof(text), "counted %lu of %lu visitors", (unsigned long) visitors,
                 (unsigned long) (2 * PEOPLE));
        board_print(text);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    board_init();
    lock = xSemaphoreCreateMutex();
    finished = xSemaphoreCreateCounting(2, 0); /* counts to 2, starts at 0 */
    configASSERT(lock != NULL && finished != NULL);
    xTaskCreate(report_task, "report", STACK_BYTES(3072), NULL, 2, NULL);
}
