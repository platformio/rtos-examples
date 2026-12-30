/* Two tasks, two locks: the display and the sensor bus */
#include "board.h"
#include "rtos.h"
#include "task_table.h"

SemaphoreHandle_t bus;
SemaphoreHandle_t display;

/* Reads the sensor, then shows the value */
static void sensor_task(void *arg)
{
    (void) arg;

    for (;;) {
        xSemaphoreTake(bus, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(20)); /* the sensor answers */
        xSemaphoreTake(display, portMAX_DELAY);
        board_print("sensor: new value on the display");
        xSemaphoreGive(display);
        xSemaphoreGive(bus);
        vTaskDelay(pdMS_TO_TICKS(480));
    }
}

/* Draws the menu, with the state of the sensor in it */
static void menu_task(void *arg)
{
    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1010));
#ifdef SAME_ORDER
        xSemaphoreTake(bus, portMAX_DELAY);
        xSemaphoreTake(display, portMAX_DELAY);
#else
        xSemaphoreTake(display, portMAX_DELAY);
        xSemaphoreTake(bus, portMAX_DELAY);
#endif
        board_print("menu: drawn");
        xSemaphoreGive(bus);
        xSemaphoreGive(display);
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
    bus = xSemaphoreCreateMutex();
    display = xSemaphoreCreateMutex();
    configASSERT(bus != NULL && display != NULL);
    xTaskCreate(sensor_task, "sensor", STACK_BYTES(2048), NULL, 1, NULL);
    xTaskCreate(menu_task, "menu", STACK_BYTES(2048), NULL, 1, NULL);
    xTaskCreate(table_task, "table", STACK_BYTES(3072), NULL, 2, NULL);
}
