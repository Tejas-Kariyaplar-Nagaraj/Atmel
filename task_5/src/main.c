#include "ses_led.h"
#include "ses_button.h"
#include "ses_scheduler.h"
#include "ses_display.h"
#include "ses_fan.h"
#include "ses_adc.h"
#include <stdio.h>
#include "ses_fanspeed.h"
#include <util/atomic.h>
#include <stdbool.h>
#include <avr/interrupt.h>

static bool fanIsOn= false;
static uint8_t pwmValue=0;
void checkPushButtonFan(void* param);

void debounceButtons(void* param){
    button_checkState();
}

void checkPushButton(void){
    checkPushButtonFan(NULL);
}

void checkPushButtonFan(void* param){
    fanIsOn=!fanIsOn;
    if(fanIsOn){
        fan_enable();
    }
    else{
        fan_disable();
    }
}

void readPotAndUdateDutyCycle(void* param){
   
    uint16_t adcValue = adc_read(ADC_POTI_CH);  // 0–1023
    pwmValue = adcValue >> 2;           // Scale to 0–255
    if(fanIsOn){
        fan_setDutyCycle(pwmValue);
    }
    
}

void updateDisplay(void* Param){
    display_clear();
    display_setCursor(0, 0); 
    fprintf(displayout, "Duty:%3u",pwmValue);
    display_update();
    
    uint16_t rpm = fanspeed_getRecent();
    uint16_t rpmFiltered = fanspeed_getFiltered();

    display_setCursor(0, 1); 
    fprintf(displayout, "RPM :%4u",rpm);
    display_update();

    display_setCursor(0, 2); 
    fprintf(displayout, "RPM Filtered:%4u",rpmFiltered);
    display_update();

}

int main(void){
    button_initScheduler();
    adc_init();
    led_redInit();
    led_yellowInit();
    fan_init();
    fanspeed_init();
    scheduler_init();
    display_init();
    sei();
    

    
    // Task: Button debounce every 5ms
    static task_descriptor_t debounceTask;
    debounceTask.task=debounceButtons;
    debounceTask.param=NULL;
    debounceTask.expire=5;
    debounceTask.period=5;
    debounceTask.execute=0;
    scheduler_add(&debounceTask);

    // Task: Toggle fan using button
    button_setPushButtonCallback(checkPushButton);

    // 3. Potentiometer Task
    static task_descriptor_t potTask;
    potTask.task = readPotAndUdateDutyCycle;
    potTask.param = NULL;
    potTask.expire = 100;  //100ms pot read
    potTask.period = 100;
    potTask.execute=0;
    scheduler_add(&potTask);

    // Display task: show fan speed and duty
    static task_descriptor_t displayTask;
    displayTask.task =updateDisplay;
    displayTask.param =NULL;
    displayTask.expire =1000;
    displayTask.period =1000;
    displayTask.execute=0;
    scheduler_add(&displayTask);

    scheduler_run();

return 0;
}