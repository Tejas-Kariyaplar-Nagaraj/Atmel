#include "ses_led.h"
#include "ses_timer.h"
#include <util/atomic.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>
#include "ses_button.h"



volatile uint16_t softwareCounter = 0;

void softwareTimer(void) {
    softwareCounter++;
    if (softwareCounter >= 1000) {   // Toggle every 1000 ms = 1 sec
        led_yellowToggle();
        softwareCounter = 0;
    }
}

int main(void) {
    led_yellowInit();
    timer0_setCallback(softwareTimer);
    timer0_start();
    sei();  // Enable global interrupts

    while (1) {
        // Nothing to do here; all handled by timer interrupt and callback
    }
}