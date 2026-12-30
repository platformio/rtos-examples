/* The sensor task sends a value to a more important task. What does the scheduler do? */
#include "board.h"
#include "recorder.h"
#include "rtos.h"

static QueueHandle_t queue;

static void sensor_task(void *arg)
{
    uint32_t value = 0;

    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(100));
        value++;
        xQueueSend(queue, &value, 0);
    }
}

static void alarm_task(void *arg)
{
    uint32_t value;

    (void) arg;

    for (;;) {
        xQueueReceive(queue, &value, portMAX_DELAY);
        board_led_toggle();
    }
}

static void printer_task(void *arg)
{
    (void) arg;

    vTaskDelay(pdMS_TO_TICKS(50));
    recorder_start();
    vTaskDelay(pdMS_TO_TICKS(200));
    recorder_print();
    vTaskDelete(NULL);
}

void app_main(void)
{
    board_init();
    queue = xQueueCreate(4, sizeof(uint32_t));
    configASSERT(queue != NULL);
    xTaskCreate(sensor_task, "sensor", STACK_BYTES(1024), NULL, 1, NULL);
    xTaskCreate(alarm_task, "alarm", STACK_BYTES(1024), NULL, 2, NULL);
    xTaskCreate(printer_task, "printer", STACK_BYTES(2048), NULL, 3, NULL);
}
