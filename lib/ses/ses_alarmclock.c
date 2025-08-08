#include "ses_alarmclock.h"
#include "ses_led.h"
#include "ses_display.h"
#include "ses_scheduler.h"
#include "ses_clock.h"
#include <stdio.h>

// Forward declarations
fsm_return_status_t state_uninitialized(fsm_t*, const event_t*);
fsm_return_status_t state_setHour(fsm_t*, const event_t*);
fsm_return_status_t state_setMinute(fsm_t*, const event_t*);
fsm_return_status_t state_running(fsm_t*, const event_t*);
fsm_return_status_t state_setAlarmHour(fsm_t*, const event_t*);
fsm_return_status_t state_setAlarmMinute(fsm_t*, const event_t*);
fsm_return_status_t state_alarmRinging(fsm_t*, const event_t*);

// Initialize FSM
void alarmClock_init(fsm_t* fsm) {
    fsm->state = state_uninitialized;
    fsm->isAlarmEnabled = false;
    fsm->alarmTriggered = false;
    fsm->alarmTimerCount = 0;
    const event_t entryEvent = {.signal = ENTRY};
    fsm->state(fsm, &entryEvent);
}

// Dispatch function
void alarmClock_dispatch(fsm_t* fsm, const event_t* e) {
    const event_t entryEvent = {.signal = ENTRY};
    const event_t exitEvent = {.signal = EXIT};
    state_t s = fsm->state;
    fsm_return_status_t r = fsm->state(fsm, e);
    if (r == RET_TRANSITION) {
        s(fsm, &exitEvent);
        fsm->state(fsm, &entryEvent);
    }
}

// Uninitialized State and set hours
fsm_return_status_t state_uninitialized(fsm_t* fsm, const event_t* e) {
    switch (e->signal) {
        case ENTRY:
            display_clear();
            display_setCursor(0, 0);
            fprintf(displayout, "--:--");
            display_setCursor(0, 1);
            fprintf(displayout, "SET TIME");
            display_update();
            fsm->timeSet.hour = 0;
            return RET_HANDLED;
        case ROTARY_PRESSED:
            fsm->timeSet.hour = (fsm->timeSet.hour + 1) % 24;
            return RET_HANDLED;
        case PUSHBUTTON_PRESSED:
            fsm->state = state_setMinute;
            return RET_TRANSITION;
        default:
            return RET_IGNORED;
    }
}

// Set Minute State
fsm_return_status_t state_setMinute(fsm_t* fsm, const event_t* e) {
    switch (e->signal) {
        case ENTRY:
            fsm->timeSet.minute = 0;
            display_clear();
            display_setCursor(0, 0);
            fprintf(displayout, "%02u:--", fsm->timeSet.hour);
            display_setCursor(0, 1);
            fprintf(displayout, "SET MINUTES");
            display_update();
            return RET_HANDLED;
        case ROTARY_PRESSED:
            fsm->timeSet.minute = (fsm->timeSet.minute + 1) % 60;
            return RET_HANDLED;
        case PUSHBUTTON_PRESSED:
            scheduler_setTime(timeToSystemTime(fsm->timeSet));
            fsm->state = state_running;
            return RET_TRANSITION;
        default:
            return RET_IGNORED;
    }
}

// Normal Operation
fsm_return_status_t state_running(fsm_t* fsm, const event_t* e) {
    switch (e->signal) {
        case ENTRY:
            return RET_HANDLED;
        case ROTARY_PRESSED:
            fsm->isAlarmEnabled = !fsm->isAlarmEnabled;
            if (fsm->isAlarmEnabled)
                led_yellowOn();
            else
                led_yellowOff();
            return RET_HANDLED;
        case PUSHBUTTON_PRESSED:
            fsm->state = state_setAlarmHour;
            return RET_TRANSITION;
        case TIMER_TICK:{
            time_t now = systemTimeToTime(scheduler_getTime());
            if (fsm->isAlarmEnabled &&
                now.hour == fsm->alarmTime.hour &&
                now.minute == fsm->alarmTime.minute &&
                now.second == fsm->alarmTime.second) {
                fsm->state = state_alarmRinging;
                return RET_TRANSITION;
            }
            return RET_HANDLED;
        }
        default:
            return RET_IGNORED;
    }
}

// Set Alarm Hour
fsm_return_status_t state_setAlarmHour(fsm_t* fsm, const event_t* e) {
    switch (e->signal) {
        case ENTRY:
            fsm->timeSet.hour = 0;
            display_clear();
            fprintf(displayout, "Set Alarm %02u:--", fsm->timeSet.hour);
            display_update();
            return RET_HANDLED;
        case ROTARY_PRESSED:
            fsm->timeSet.hour = (fsm->timeSet.hour + 1) % 24;
            return RET_HANDLED;
        case PUSHBUTTON_PRESSED:
            fsm->state = state_setAlarmMinute;
            return RET_TRANSITION;
        default:
            return RET_IGNORED;
    }
}

// Set Alarm Minute
fsm_return_status_t state_setAlarmMinute(fsm_t* fsm, const event_t* e) {
    switch (e->signal) {
        case ENTRY:
            fsm->timeSet.minute = 0;
            display_clear();
            fprintf(displayout, "Set Alarm %02u:%02u", fsm->timeSet.hour, fsm->timeSet.minute);
            display_update();
            return RET_HANDLED;
        case ROTARY_PRESSED:
            fsm->timeSet.minute = (fsm->timeSet.minute + 1) % 60;
            return RET_HANDLED;
        case PUSHBUTTON_PRESSED:
            fsm->alarmTime = fsm->timeSet;
            fsm->state = state_running;
            return RET_TRANSITION;
        default:
            return RET_IGNORED;
    }
}

// Alarm Ringing
fsm_return_status_t state_alarmRinging(fsm_t* fsm, const event_t* e) {
    switch (e->signal) {
        case ENTRY:
            fsm->alarmTriggered = true;
            fsm->alarmTimerCount = 5000; // 5 seconds timeout
            led_redOn();
            return RET_HANDLED;
        case PUSHBUTTON_PRESSED:
        case ROTARY_PRESSED:
        case TIME_MATCHES_ALARM:  // You can keep this or use a timer callback event
            fsm->alarmTriggered = false;
            led_redOff();
            fsm->state = state_running;
            return RET_TRANSITION;
        default:
            return RET_IGNORED;
    }
}
