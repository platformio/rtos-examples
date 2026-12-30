#include "recorder.h"

#include <stdbool.h>
#include <stdio.h>

#include "board.h"
#include "rtos.h"

#define EVENTS 100
#define MAX_TASKS 10

static struct {
    uint32_t tick;
    uint8_t task;
    char event;
} events[EVENTS];

static volatile uint32_t count;
static volatile bool recording;

/* The kernel calls this in the middle of its work: no printing, no waiting, no FreeRTOS */
void recorder_add(char event, uint32_t task, uint32_t tick)
{
    if (recording && count < EVENTS) {
        events[count].tick = tick;
        events[count].task = (uint8_t) task;
        events[count].event = event;
        count++;
    }
}

void recorder_start(void)
{
    count = 0;
    recording = true;
}

void recorder_print(void)
{
    static TaskStatus_t tasks[MAX_TASKS];
    UBaseType_t number_of_tasks;
    char text[60];

    recording = false;
    number_of_tasks = uxTaskGetSystemState(tasks, MAX_TASKS, NULL);
    for (uint32_t i = 0; i < count; i++) {
        const char *name = "?";

        for (UBaseType_t t = 0; t < number_of_tasks; t++) {
            if (tasks[t].xTaskNumber == events[i].task) {
                name = tasks[t].pcTaskName;
            }
        }
        snprintf(text, sizeof(text), "tick %lu: %-7s %s", (unsigned long) events[i].tick, name,
                 events[i].event == 'R' ? "RUNS" : "is ready");
        board_print(text);
    }
}
