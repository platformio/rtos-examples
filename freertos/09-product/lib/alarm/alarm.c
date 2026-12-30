#include "alarm.h"

bool alarm_update(bool on, int32_t temperature)
{
    if (on) {
        return temperature > ALARM_OFF;
    }
    return temperature >= ALARM_ON;
}
