#include <avr/interrupt.h>
#include <util/delay.h>

#include "ses_usbserial.h"
#include "ses_display.h"

int main(void) {
    // Initialization
    usbserial_init();         // Initialize USB serial
    display_init();           // Initialize display
    sei();                    // Enable global interrupts (for USB to work)


    while (1) {
        // Print to USB serial
        fprintf(serialout, "Your USB output goes here\n\n");

        // Print to display
        display_setCursor(0, 0); // column 0, row 0
        fprintf(displayout, "Your display output goes here!");
        display_update();        // Update the screen

        _delay_ms(1000);         // Wait 1 second
    }

    return 0;
}