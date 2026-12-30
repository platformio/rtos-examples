/* The radio needs the network and the time. It waits until both are ready. */
#include "board.h"
#include "rtos.h"

#define NETWORK_READY (1 << 0)
#define TIME_READY (1 << 1)

static EventGroupHandle_t ready;

static void network_task(void *arg)
{
    (void) arg;

    vTaskDelay(pdMS_TO_TICKS(1200));
    board_print("network ready");
    xEventGroupSetBits(ready, NETWORK_READY);
    vTaskDelete(NULL);
}

static void clock_task(void *arg)
{
    (void) arg;

    vTaskDelay(pdMS_TO_TICKS(3100));
    board_print("time ready");
    xEventGroupSetBits(ready, TIME_READY);
    vTaskDelete(NULL);
}

static void radio_task(void *arg)
{
    (void) arg;

    board_print("radio waits for the network and the time");
    /* pdFALSE: leave the bits set. pdTRUE: wait for all of them, not for one */
    xEventGroupWaitBits(ready, NETWORK_READY | TIME_READY, pdFALSE, pdTRUE, portMAX_DELAY);
    board_print("radio starts");
    vTaskDelete(NULL);
}

void app_main(void)
{
    board_init();
    ready = xEventGroupCreate();
    configASSERT(ready != NULL);
    xTaskCreate(radio_task, "radio", STACK_BYTES(2048), NULL, 1, NULL);
    xTaskCreate(network_task, "network", STACK_BYTES(2048), NULL, 1, NULL);
    xTaskCreate(clock_task, "clock", STACK_BYTES(2048), NULL, 1, NULL);
}
