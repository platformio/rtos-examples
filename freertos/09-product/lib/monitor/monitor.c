#include "monitor.h"

#include "alarm.h"
#include "rtos.h"

typedef struct {
    int32_t temperature;
    bool alarm;
} event_t;

static const monitor_config_t *config;
static QueueHandle_t events;

static void sensor_task(void *arg)
{
    TickType_t last = xTaskGetTickCount();
    bool alarm = false;

    (void) arg;

    for (;;) {
        int32_t temperature = config->read();
        bool now = alarm_update(alarm, temperature);

        if (now != alarm) {
            event_t event = {.temperature = temperature, .alarm = now};

            if (xQueueSend(events, &event, 0) == pdTRUE) {
                alarm = now; /* queue full: try again in the next round */
            }
        }
        config->alive();
        vTaskDelayUntil(&last, pdMS_TO_TICKS(MONITOR_PERIOD_MS));
    }
}

static void report_task(void *arg)
{
    event_t event;

    (void) arg;

    for (;;) {
        xQueueReceive(events, &event, portMAX_DELAY);
        config->report(event.temperature, event.alarm);
    }
}

void monitor_start(const monitor_config_t *monitor_config)
{
    BaseType_t ok;

    config = monitor_config;
    events = xQueueCreate(4, sizeof(event_t));
    configASSERT(events != NULL);
    ok = xTaskCreate(sensor_task, "sensor", STACK_BYTES(3072), NULL, 3, NULL);
    configASSERT(ok == pdPASS);
    ok = xTaskCreate(report_task, "report", STACK_BYTES(3072), NULL, 2, NULL);
    configASSERT(ok == pdPASS);
}
