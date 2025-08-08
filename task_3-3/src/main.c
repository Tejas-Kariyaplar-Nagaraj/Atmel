#include "ses_led.h"
#include "ses_button.h"
#include <util/atomic.h>
#include <avr/interrupt.h>


void toggleRed(void) {
    led_redToggle();
}

void toggleGreen(void) {
    led_greenToggle();
}

int main(void) {
    led_redInit();
    led_greenInit();
    button_init(true);  // Enable debouncing
    button_setRotaryButtonCallback(toggleRed);
    button_setPushButtonCallback(toggleGreen);
    
    sei();  // Enable global interrupts

    while (1) {
        // Idle loop, all actions handled by interrupts
    }
}