#ifndef SES_ALARMCLOCK_H_
#define SES_ALARMCLOCK_H_

#include <stdint.h>
#include <stdbool.h>
#include "ses_clock.h"   // for time_t
#include "ses_led.h"
#include "ses_display.h"

/* EVENT TYPES */
typedef enum {
    ENTRY,
    EXIT,
    ROTARY_PRESSED,
    PUSHBUTTON_PRESSED,
    TIMER_TICK,
    TIME_MATCHES_ALARM
} event_signal_t;

/* EVENT STRUCT */
typedef struct {
    event_signal_t signal;
} event_t;

/* FORWARD DECLARATION OF FSM STRUCT */
typedef struct fsm_s fsm_t;

/* STATE RETURN STATUS */
typedef enum {
    RET_HANDLED,
    RET_IGNORED,
    RET_TRANSITION
} fsm_return_status_t;

/* STATE FUNCTION POINTER */
typedef fsm_return_status_t (*state_t)(fsm_t* fsm, const event_t* e);

/* FSM STRUCTURE */
struct fsm_s {
    state_t state;          // Pointer to current state function
    bool isAlarmEnabled;    // Alarm on/off flag
    time_t timeSet;         // Time being configured (system/alarm)
    time_t alarmTime;       // Stored alarm time
    bool alarmTriggered;    // Whether the alarm is ringing
    uint16_t alarmTimerCount;    // Counter for auto-dismiss
};

/* PUBLIC FUNCTIONS */
void alarmClock_init(fsm_t* fsm);
void alarmClock_dispatch(fsm_t* fsm, const event_t* e);

#endif /* SES_ALARMCLOCK_H_ */
