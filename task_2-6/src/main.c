#include <util/delay.h>
#include "ses_led.h"
#include "ses_button.h"
#include "ses_display.h"
#include "ses_usbserial.h"

int  main(void){
    led_redInit();
    led_greenInit();
    button_init();
    display_init();
    usbserial_init();
    sei();

    uint16_t seconds = 0;

    while (1) {
        // Check buttons
        if (button_isRotaryButtonPressed()) {
            led_redOn();
        } else {
            led_redOff();
        }

        if (button_isPushButtonPressed()) {
            led_greenOn();
        } else {
            led_greenOff();
        }

        // Display seconds since reset
        display_clear();
        display_setCursor(0, 0);
        fprintf(displayout, "Seconds: %d", seconds);
        display_update();

         // Wait 500 ms and increment counter
        _delay_ms(100);
        seconds++;
    }
    return 0;
}
