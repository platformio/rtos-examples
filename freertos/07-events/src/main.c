#include <stdio.h>

#include "board.h"
#include "room_monitor.h"
#include "rtos.h"

static void read_and_report(void)
{
    static room_monitor_t monitor;
    static uint32_t reading;
    char text[40];
    int32_t t;

    vTaskDelay(pdMS_TO_TICKS(700)); /* the slow sensor */
    t = room_monitor_update(&monitor, room_sensor_read(reading++));
    snprintf(text, sizeof(text), "temperature %ld.%ld C", (long) (t / 10), (long) (t % 10));
    board_print(text);
}

static void heartbeat_callback(TimerHandle_t timer)
{
    (void) timer;

    board_led_toggle();
    board_print("heartbeat");
}

#ifdef SLOW_CALLBACK

static void sensor_callback(TimerHandle_t timer)
{
    (void) timer;

    read_and_report();
}

#else

static TaskHandle_t sensor;

static void sensor_callback(TimerHandle_t timer)
{
    (void) timer;

    xTaskNotifyGive(sensor);
}

static void sensor_task(void *arg)
{
    (void) arg;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        read_and_report();
    }
}

#endif

void app_main(void)
{
    TimerHandle_t heartbeat_timer;
    TimerHandle_t sensor_timer;

    board_init();
#ifndef SLOW_CALLBACK
    xTaskCreate(sensor_task, "sensor", STACK_BYTES(3072), NULL, 1, &sensor);
#endif
    /* name, period, repeat, id, callback */
    heartbeat_timer =
        xTimerCreate("heartbeat", pdMS_TO_TICKS(500), pdTRUE, NULL, heartbeat_callback);
    sensor_timer = xTimerCreate("sensor", pdMS_TO_TICKS(2000), pdTRUE, NULL, sensor_callback);
    configASSERT(heartbeat_timer != NULL && sensor_timer != NULL);
    xTimerStart(heartbeat_timer, 0);
    xTimerStart(sensor_timer, 0);
}
