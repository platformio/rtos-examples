/* Many small blocks come and go. Is there still room for a large one? */
#include <stdio.h>

#include "board.h"
#include "rtos.h"

#define BLOCKS 40

static void heap_task(void *arg)
{
    void *small[BLOCKS];
    void *large;
    char text[60];

    (void) arg;

    for (int i = 0; i < BLOCKS; i++) {
        small[i] = pvPortMalloc(100);
    }
    for (int i = 0; i < BLOCKS; i++) {
        vPortFree(small[i]);
    }
    snprintf(text, sizeof(text), "%lu bytes free", (unsigned long) xPortGetFreeHeapSize());
    board_print(text);

    large = pvPortMalloc(4000);
    board_print(large != NULL ? "4000 bytes in one piece: yes" : "4000 bytes in one piece: no");
    vPortFree(large);
    vTaskDelete(NULL);
}

void app_main(void)
{
    board_init();
    xTaskCreate(heap_task, "heap", STACK_BYTES(2048), NULL, 1, NULL);
}
