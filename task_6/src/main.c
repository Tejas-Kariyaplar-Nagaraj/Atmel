#include <avr/io.h>
#include <util/delay.h>
#include "ses_scheduler.h"
#include "ses_led.h"
#include "ses_button.h"
#include "ses_display.h"
#include "ses_alarmclock.h"
#include "ses_display.h"
#include <util/atomic.h>
#include <stdbool.h>
#include <avr/interrupt.h>

fsm_t alarmFsm;
void alarmTimeoutTask(void* param);

/* ========== Button Callback Wrappers ========== */

void rotaryButtonCallback(void) {
    event_t e = {.signal = ROTARY_PRESSED};
    alarmClock_dispatch(&alarmFsm, &e);
}

void pushButtonCallback(void) {
    event_t e = {.signal = PUSHBUTTON_PRESSED};
    alarmClock_dispatch(&alarmFsm, &e);
}

// --- Time tracking ---
static uint8_t prevSecond = 255;  // Invalid start value

// --- Timer task to update display, check alarm, blink green LED ---
void displayTask(void* param) {
    time_t now = systemTimeToTime(scheduler_getTime());

    // Update display only once per second
    if (now.second != prevSecond) {
        display_setCursor(0, 0);
        fprintf(displayout, "%02u:%02u:%02u", now.hour, now.minute, now.second);
        display_update();
        prevSecond = now.second;

        // Blink green LED once per second
        led_greenToggle();
    }

    // Check if alarm should ring
    if (alarmFsm.isAlarmEnabled && !alarmFsm.alarmTriggered &&
        now.hour == alarmFsm.alarmTime.hour &&
        now.minute == alarmFsm.alarmTime.minute &&
        now.second == alarmFsm.alarmTime.second) {
        
        event_t e = {.signal = TIME_MATCHES_ALARM};
        alarmClock_dispatch(&alarmFsm, &e);
    }

    // Handle auto stop of alarm
    static task_descriptor_t autooff;
    autooff.task = alarmTimeoutTask;
    autooff.param = NULL;
    autooff.expire = 5000;
    autooff.period = 5000;
    autooff.execute=0;
    scheduler_add(&autooff);
}

// Alarm timeout callback (triggered by one-shot scheduler task after 5s)
void alarmTimeoutTask(void* param) {
    event_t e = {.signal = TIME_MATCHES_ALARM};  // You can rename this to ALARM_TIMEOUT if preferred
    alarmClock_dispatch(&alarmFsm, &e);
}

/* ========== Main ========== */

int main(void) {
    // Init system modules
    led_redInit();
    led_yellowInit();
    led_greenInit();
    button_initScheduler();
    display_init();
    scheduler_init();
    sei();

    // Setup FSM
    alarmClock_init(&alarmFsm);

    // Register button callbacks (deferred execution)
    button_setRotaryButtonCallback(rotaryButtonCallback);
    button_setPushButtonCallback(pushButtonCallback); // center push button

    // Schedule periodic tick task
    static task_descriptor_t displayUpdateTask;
    displayUpdateTask.task = displayTask;
    displayUpdateTask.param = NULL;
    displayUpdateTask.expire = 1000;
    displayUpdateTask.period = 1000;
    displayUpdateTask.execute=0;
    scheduler_add(&displayUpdateTask);

    
    

    // Start scheduler loop
    scheduler_run();
}
