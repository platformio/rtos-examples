/* Passes readings from one task to another. The same on every chip. */
#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t number;
    int32_t temperature;
} reading_t;

void readings_init(void);

/* Does not wait. Returns false when the queue is full: the reading is lost. */
bool readings_send(const reading_t *reading);

/* Waits until a reading comes. */
void readings_receive(reading_t *reading);
