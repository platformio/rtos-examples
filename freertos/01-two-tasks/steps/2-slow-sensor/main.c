/* Step 2: the same loop, but the sensor needs 700 ms for an answer. */
#include <stdbool.h>
#include <stdio.h>

#include "board.h"
#include "room_monitor.h"

static void wait_ms(uint32_t ms)
{
    uint32_t start = board_millis();

    while (board_millis() - start < ms) {
    }
}

static bool is_time(uint32_t now, uint32_t next)
{
    return (int32_t) (now - next) >= 0; /* also right when the counter starts again at 0 */
}

int main(void)
{
    room_monitor_t monitor = {0};
    uint32_t next_heartbeat = 0;
    uint32_t next_report = 0;
    uint32_t reading = 0;
    char text[40];

    board_init();

    for (;;) {
        uint32_t now = board_millis();

        if (is_time(now, next_heartbeat)) {
            next_heartbeat += 500;
            board_led_toggle();
            board_print("heartbeat");
        }

        if (is_time(now, next_report)) {
            next_report += 2000;
            wait_ms(700); /* the slow sensor */
            int32_t t = room_monitor_update(&monitor, room_sensor_read(reading++));
            snprintf(text, sizeof(text), "temperature %ld.%ld C", (long) (t / 10), (long) (t % 10));
            board_print(text);
        }
    }
}
