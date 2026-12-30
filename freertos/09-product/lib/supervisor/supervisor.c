#include "supervisor.h"

#include <stdio.h>
#include <string.h>

#include "board.h"
#include "rtos.h"

#define MAX_TASKS 8
#define CHECK_MS 100
#define WATCHDOG_MS 1000
#define VALID 0x600DBEEF

static struct {
    const char *name;
    uint32_t longest_pause_ms;
    volatile uint32_t last_ms;
} tasks[MAX_TASKS];
static int count;

/* Survives the restart */
static BOARD_KEEP struct {
    uint32_t valid;
    char name[16];
} stuck;

int supervisor_add(const char *name, uint32_t longest_pause_ms)
{
    configASSERT(count < MAX_TASKS);
    tasks[count].name = name;
    tasks[count].longest_pause_ms = longest_pause_ms;
    tasks[count].last_ms = board_millis();
    return count++;
}

void supervisor_alive(int task)
{
    tasks[task].last_ms = board_millis();
}

static void supervisor_task(void *arg)
{
    char text[60];

    (void) arg;

    board_watchdog_start(WATCHDOG_MS);
    for (;;) {
        for (int i = 0; i < count; i++) {
            if (board_millis() - tasks[i].last_ms > tasks[i].longest_pause_ms) {
                snprintf(text, sizeof(text), "%s is stuck, the watchdog will restart the chip",
                         tasks[i].name);
                board_print(text);
                strncpy(stuck.name, tasks[i].name, sizeof(stuck.name) - 1);
                stuck.name[sizeof(stuck.name) - 1] = 0;
                stuck.valid = VALID;
                vTaskSuspend(NULL); /* nobody feeds the watchdog any more */
            }
        }
        board_watchdog_feed();
        vTaskDelay(pdMS_TO_TICKS(CHECK_MS));
    }
}

void supervisor_start(void)
{
    BaseType_t ok;
    char text[60];

    if (stuck.valid == VALID) {
        snprintf(text, sizeof(text), "restarted, because %s was stuck", stuck.name);
        board_print(text);
    }
    stuck.valid = 0;
    ok = xTaskCreate(supervisor_task, "supervisor", STACK_BYTES(3072), NULL,
                     configMAX_PRIORITIES - 1, NULL);
    configASSERT(ok == pdPASS);
}
