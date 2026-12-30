#include <stdbool.h>
#include <stdio.h>

#include "board.h"
#include "room_monitor.h"
#include "rtos.h"

#ifdef ESP_PLATFORM
#include "esp_pm.h"
#endif

volatile unsigned long wake_ups;

static volatile bool door_open;
static TaskHandle_t door;

static void sensor_task(void *arg)
{
    room_monitor_t monitor = {0};
    uint32_t reading = 0;
    TickType_t last = xTaskGetTickCount();
    unsigned long last_wake_ups = 0;
    char text[60];

    (void) arg;

    for (;;) {
        unsigned long now;
        int32_t t;

        vTaskDelayUntil(&last, pdMS_TO_TICKS(10000));
        t = room_monitor_update(&monitor, room_sensor_read(reading++));
        now = wake_ups;
        if (now != 0) {
            snprintf(text, sizeof(text), "temperature %ld.%ld C, woke up %lu times",
                     (long) (t / 10), (long) (t % 10), now - last_wake_ups);
        } else {
            snprintf(text, sizeof(text), "temperature %ld.%ld C, never slept", (long) (t / 10),
                     (long) (t % 10));
        }
        last_wake_ups = now;
        board_print(text);
    }
}

static void door_moved(void)
{
    BaseType_t door_is_next = pdFALSE;

    door_open = !door_open;
    vTaskNotifyGiveFromISR(door, &door_is_next);
    portYIELD_FROM_ISR(door_is_next);
}

static void door_task(void *arg)
{
    bool last = false;

    (void) arg;

    for (;;) {
#ifdef POLLING
        vTaskDelay(pdMS_TO_TICKS(10)); /* looks 100 times a second */
#else
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY); /* sleeps until the door moves */
#endif
        if (door_open != last) {
            last = door_open;
            board_print(last ? "door opens" : "door closes");
        }
    }
}

#ifndef ESP_PLATFORM
/* The simulator has no door: somebody comes every 14 seconds */
static void visitor_task(void *arg)
{
    (void) arg;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(14000));
        board_button_press();
    }
}
#else
static esp_err_t woke_up(int64_t slept_us, void *arg)
{
    (void) slept_us;
    (void) arg;

    wake_ups++;
    return ESP_OK;
}

static void sleep_when_idle(void)
{
    esp_pm_config_t config = {
        .max_freq_mhz = CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ,
        .min_freq_mhz = CONFIG_XTAL_FREQ,
        .light_sleep_enable = true,
    };
    esp_pm_sleep_cbs_register_config_t callbacks = {.exit_cb = woke_up};

    ESP_ERROR_CHECK(esp_pm_light_sleep_register_cbs(&callbacks));
    ESP_ERROR_CHECK(esp_pm_configure(&config));
}
#endif

void app_main(void)
{
    board_init();
    xTaskCreate(sensor_task, "sensor", STACK_BYTES(3072), NULL, 2, NULL);
    xTaskCreate(door_task, "door", STACK_BYTES(2048), NULL, 1, &door);
    board_button_init(door_moved);
#ifdef ESP_PLATFORM
    sleep_when_idle();
#else
    xTaskCreate(visitor_task, "visitor", STACK_BYTES(1024), NULL, 1, NULL);
#endif
}
