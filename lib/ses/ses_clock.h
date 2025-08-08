#ifndef SES_CLOCK_H_
#define SES_CLOCK_H_

#include <stdint.h>
#include "ses_scheduler.h"

// Human-readable time format
typedef struct {
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint16_t milli;
} time_t;

// Convert system time (ms since midnight) to time_t
time_t systemTimeToTime(system_time_t sysTime);

// Convert time_t to system time (ms since midnight)
system_time_t timeToSystemTime(time_t t);

#endif /* SES_CLOCK_H_ */