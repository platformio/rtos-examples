#include "readings.h"

#include "rtos.h"

#ifndef QUEUE_LENGTH
#define QUEUE_LENGTH 8
#endif

static QueueHandle_t queue;

void readings_init(void)
{
    queue = xQueueCreate(QUEUE_LENGTH, sizeof(reading_t));
    configASSERT(queue != NULL); /* no memory: stop here, not later */
}

bool readings_send(const reading_t *reading)
{
    return xQueueSend(queue, reading, 0) == pdTRUE;
}

void readings_receive(reading_t *reading)
{
    xQueueReceive(queue, reading, portMAX_DELAY);
}
