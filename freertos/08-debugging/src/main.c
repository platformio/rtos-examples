#include <stdio.h>

#include "board.h"
#include "rtos.h"
#include "task_table.h"

#define VALUES 1000

static volatile float average;

/* The average of the last 1000 values, 100 times a second */
static void filter_task(void *arg)
{
    static int32_t values[VALUES];
    uint32_t next = 0;
#ifdef QUICK_FILTER
    int32_t sum = 0;
#endif

    (void) arg;

    for (;;) {
        int32_t value = 210 + (int32_t) (board_millis() % 7);

#ifdef QUICK_FILTER
        sum += value - values[next]; /* the new value comes in, the oldest goes out */
        values[next] = value;
        average = (float) sum / VALUES;
#else
        float result = 0;

        values[next] = value;
        for (uint32_t i = 0; i < VALUES; i++) {
            result += (float) values[i] / VALUES;
        }
        average = result;
#endif
        next = (next + 1) % VALUES;
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

static void report_task(void *arg)
{
    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        board_led_toggle();
    }
}

static void table_task(void *arg)
{
    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(5000));
        task_table_print();
    }
}

void app_main(void)
{
    board_init();
    xTaskCreate(filter_task, "filter", STACK_BYTES(2048), NULL, 2, NULL);
    xTaskCreate(report_task, "report", STACK_BYTES(2048), NULL, 1, NULL);
    xTaskCreate(table_task, "table", STACK_BYTES(3072), NULL, 3, NULL);
}
