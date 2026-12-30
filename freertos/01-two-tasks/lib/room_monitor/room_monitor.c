#include "room_monitor.h"

int32_t room_sensor_read(uint32_t reading)
{
    static const int8_t noise[] = {0, 3, -2, 4, -3, 1, -4, 2};

    return 210 + (int32_t) (reading % 60) + noise[reading % sizeof(noise)];
}

int32_t room_monitor_update(room_monitor_t *monitor, int32_t temperature)
{
    if (monitor->readings++ == 0) {
        monitor->sum = 4 * temperature;
    } else {
        /* a new reading counts for one quarter */
        monitor->sum += temperature - monitor->sum / 4;
    }
    return monitor->sum / 4;
}
