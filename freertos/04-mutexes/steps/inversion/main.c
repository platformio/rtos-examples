/* Three tasks and one lock: how long does the most urgent task wait? */
#include <stdio.h>

#include "board.h"
#include "rtos.h"

static SemaphoreHandle_t lock;

static void work_ms(uint32_t ms)
{
    uint32_t start = board_millis();

    while (board_millis() - start < ms) {
    }
}

static void low_task(void *arg)
{
    (void) arg;

    xSemaphoreTake(lock, portMAX_DELAY);
    board_print("low: has the lock, works 100 ms");
    work_ms(100);
    board_print("low: gives the lock back");
    xSemaphoreGive(lock);
    vTaskDelete(NULL);
}

static void middle_task(void *arg)
{
    (void) arg;

    vTaskDelay(pdMS_TO_TICKS(20));
    board_print("middle: works 1000 ms, needs no lock");
    work_ms(1000);
    board_print("middle: finished");
    vTaskDelete(NULL);
}

static void high_task(void *arg)
{
    uint32_t start;
    char text[40];

    (void) arg;

    vTaskDelay(pdMS_TO_TICKS(10));
    board_print("high: wants the lock");
    start = board_millis();
    xSemaphoreTake(lock, portMAX_DELAY);
    snprintf(text, sizeof(text), "high: waited %lu ms", (unsigned long) (board_millis() - start));
    board_print(text);
    xSemaphoreGive(lock);
    vTaskDelete(NULL);
}

void app_main(void)
{
    board_init();
#ifdef WITH_MUTEX
    lock = xSemaphoreCreateMutex();
#else
    lock = xSemaphoreCreateBinary();
    xSemaphoreGive(lock); /* a binary semaphore starts empty */
#endif
    configASSERT(lock != NULL);
    xTaskCreate(low_task, "low", STACK_BYTES(3072), NULL, 1, NULL);
    xTaskCreate(middle_task, "middle", STACK_BYTES(3072), NULL, 2, NULL);
    xTaskCreate(high_task, "high", STACK_BYTES(3072), NULL, 3, NULL);
}
