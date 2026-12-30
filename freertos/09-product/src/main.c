/* Connects the parts: this sensor, this output, this supervisor */
#include <stdio.h>

#include "board.h"
#include "monitor.h"
#include "room_monitor.h"
#include "rtos.h"
#include "supervisor.h"

static int sensor;

static int32_t read_sensor(void)
{
    static uint32_t reading;

#ifdef SENSOR_HANGS
    if (reading == 20) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY); /* waits for an answer that never comes */
    }
#endif
    return room_sensor_read(reading++) + 80; /* a warm room */
}

static void report(int32_t temperature, bool alarm)
{
    char text[40];

    snprintf(text, sizeof(text), "%ld.%ld C, alarm %s", (long) (temperature / 10),
             (long) (temperature % 10), alarm ? "on" : "off");
    board_print(text);
}

static void alive(void)
{
    supervisor_alive(sensor);
}

#ifdef BLIND_WATCHDOG
/* Do not do this: the timer feeds the watchdog, no matter what the tasks do */
static void feed_callback(TimerHandle_t timer)
{
    static bool started;

    (void) timer;

    if (!started) {
        board_watchdog_start(1000);
        started = true;
    }
    board_watchdog_feed();
}
#endif

static void heartbeat_callback(TimerHandle_t timer)
{
    (void) timer;

    board_led_toggle();
    board_print("heartbeat");
}

void app_main(void)
{
    static const monitor_config_t config = {
        .read = read_sensor,
        .report = report,
        .alive = alive,
    };
    TimerHandle_t heartbeat;

    board_init();
    board_print("start");
    sensor = supervisor_add("sensor", 1000);
#ifdef BLIND_WATCHDOG
    xTimerStart(xTimerCreate("feed", pdMS_TO_TICKS(100), pdTRUE, NULL, feed_callback), 0);
#else
    supervisor_start();
#endif
    heartbeat = xTimerCreate("heartbeat", pdMS_TO_TICKS(1000), pdTRUE, NULL, heartbeat_callback);
    configASSERT(heartbeat != NULL);
    xTimerStart(heartbeat, 0);
    monitor_start(&config);
}
