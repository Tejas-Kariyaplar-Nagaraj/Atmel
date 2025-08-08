#include "ses_led.h"
#include "ses_button.h"
#include "ses_timer.h"
#include "ses_scheduler.h"
#include "ses_display.h"
#include <util/atomic.h>
#include <stdbool.h>
#include <avr/interrupt.h>


typedef enum {
    LED_COLOR_GREEN ,
    LED_COLOR_YELLOW,
    LED_COLOR_RED
}led_color_t;

/* === Global Task Descriptors === */
task_descriptor_t greenToggleTask;
task_descriptor_t buttonDebounceTask;
task_descriptor_t yellowOffTask;
task_descriptor_t stopwatchTask;

/* === Global State Variables === */

volatile bool yellowLedOn = false;
static bool stopwatchRunning = false;
static uint16_t stopwatchTime = 0;  // Time in 100 ms units
void checkPushButtonWithParam(void* param);



/* === Tasks === */

// Toggle green Led
void toggleLedTask(void* param) {
    led_color_t color = *(led_color_t*)param;

    switch (color) {
        case LED_COLOR_GREEN:
            led_greenToggle();
            break;
        case LED_COLOR_YELLOW:
            led_yellowToggle();
            break;
        case LED_COLOR_RED:
            led_redToggle();
            break;
    }
}

// Button Debounce Task
void debounceTask(void* param) {
    button_checkState();  // Call debouncing function every 5 ms
}

//Turn off yellow LED
void ledOff(void* param){
    led_color_t color =*(led_color_t*)param;
    switch (color)
    {
    case LED_COLOR_GREEN:
            led_greenOff();
            break;
        case LED_COLOR_YELLOW:
            led_yellowOff();
            yellowLedOn=false;
            break;
        case LED_COLOR_RED:
            led_redOff();
            break;
    }
}
// check push botton dummy resolve argument issue
void checkPushButton(void){
checkPushButtonWithParam(NULL);
}

// Check push botton yellow led task
void checkPushButtonWithParam(void* param){
    if(!yellowLedOn){
        led_yellowOn();
        yellowLedOn=true;

        // yellow led off in 5 sec
        static led_color_t yellowColor = LED_COLOR_YELLOW;
        yellowOffTask.task = ledOff;
        yellowOffTask.param = &yellowColor;
        yellowOffTask.expire = 5000;
        yellowOffTask.period = 0;
        yellowOffTask.execute = 0;
        scheduler_add(&yellowOffTask);
    }
    else{
        static led_color_t yellowColor = LED_COLOR_YELLOW;
        ledOff(&yellowColor);
        yellowLedOn = false;
        scheduler_remove(&yellowOffTask);
    }

}

// Rotary button toggles stopwatch
void startStopWatch() {
    stopwatchRunning = !stopwatchRunning;
}

void updateStopwatchAndDisplay(void* param){
    if(stopwatchRunning){
        stopwatchTime++;  // 100ms = 0.1s
    }

    uint16_t sec = stopwatchTime/10;
    uint8_t tenth = stopwatchTime%10;

    display_clear();
    display_setCursor(0,0);
    fprintf(displayout,"Time: %02u.%u",sec,tenth);
    display_update();


}


int main(void){
    display_init();
    led_greenInit();
    led_yellowInit();
    scheduler_init();
    button_initScheduler();
    display_clear();

    sei();

    
    // Green LED toggle task setup
    static led_color_t greenColor = LED_COLOR_GREEN;
    greenToggleTask.task = toggleLedTask;
    greenToggleTask.param = &greenColor;
    greenToggleTask.expire = 2000;
    greenToggleTask.period = 2000;
    greenToggleTask.execute = 0;
    scheduler_add(&greenToggleTask);

    // Set up debounce task
    buttonDebounceTask.task = debounceTask;
    buttonDebounceTask.param = NULL;
    buttonDebounceTask.expire = 5;      // First run after 5 ms
    buttonDebounceTask.period = 5;      // Repeat every 5 ms
    buttonDebounceTask.execute = 0;
    scheduler_add(&buttonDebounceTask); 

     // Register callback for push button
    button_setPushButtonCallback(checkPushButton);
    button_setRotaryButtonCallback(startStopWatch);

    //Stop watch
    stopwatchTask.task = updateStopwatchAndDisplay;
    stopwatchTask.param = NULL;
    stopwatchTask.expire = 100;
    stopwatchTask.period = 100;
    stopwatchTask.execute = 0;
    scheduler_add(&stopwatchTask);


    scheduler_run();



    return 0;
}