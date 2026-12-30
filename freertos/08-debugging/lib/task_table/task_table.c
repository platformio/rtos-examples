#include "task_table.h"

#include <stdio.h>

#include "board.h"
#include "rtos.h"

#define MAX_TASKS 20

/* The kernel numbers the tasks in the order of their creation, starting with 1 */
static uint32_t last_run_time[MAX_TASKS + 1];

static const char *state_name(eTaskState state)
{
    switch (state) {
    case eRunning:
        return "Running";
    case eReady:
        return "Ready";
    case eBlocked:
        return "Blocked";
    case eSuspended:
        return "Suspended";
    default:
        return "Deleted";
    }
}

void task_table_print(void)
{
    static TaskStatus_t tasks[MAX_TASKS];
    static uint32_t last_total;
    configRUN_TIME_COUNTER_TYPE now;
    uint32_t total;
    char line[70];
    UBaseType_t count = uxTaskGetSystemState(tasks, MAX_TASKS, &now);

    total = (uint32_t) now - last_total;
    last_total = (uint32_t) now;
    board_print("task         state      prio   cpu  stack left");

    for (UBaseType_t i = 0; i < count; i++) {
        uint32_t run_time = (uint32_t) tasks[i].ulRunTimeCounter;
        uint32_t used = 0;

        if (tasks[i].xTaskNumber <= MAX_TASKS) {
            used = run_time - last_run_time[tasks[i].xTaskNumber];
            last_run_time[tasks[i].xTaskNumber] = run_time;
        }
        snprintf(line, sizeof(line), "%-12s %-10s %4u %4lu%%  %5lu bytes", tasks[i].pcTaskName,
                 state_name(tasks[i].eCurrentState), (unsigned) tasks[i].uxCurrentPriority,
                 (unsigned long) (total >= 100 ? used / (total / 100) : 0),
                 (unsigned long) (tasks[i].usStackHighWaterMark * sizeof(StackType_t)));
        board_print(line);
    }
}
