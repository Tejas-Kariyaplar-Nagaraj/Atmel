#include "ses_clock.h"

#define MS_PER_SECOND 1000
#define MS_PER_MINUTE (60 * MS_PER_SECOND)
#define MS_PER_HOUR   (60 * MS_PER_MINUTE)
#define MS_PER_DAY    (24 * MS_PER_HOUR)

time_t systemTimeToTime(system_time_t sysTime) {
    time_t t;

    sysTime = sysTime % MS_PER_DAY;  // Wrap around after 24h

    t.hour = sysTime / MS_PER_HOUR;
    sysTime %= MS_PER_HOUR;

    t.minute = sysTime / MS_PER_MINUTE;
    sysTime %= MS_PER_MINUTE;

    t.second = sysTime / MS_PER_SECOND;
    sysTime %= MS_PER_SECOND;

    t.milli = sysTime;

    return t;
}

system_time_t timeToSystemTime(time_t t) {
    return ((system_time_t)t.hour * MS_PER_HOUR) +
           ((system_time_t)t.minute * MS_PER_MINUTE) +
           ((system_time_t)t.second * MS_PER_SECOND) +
           t.milli;
}
