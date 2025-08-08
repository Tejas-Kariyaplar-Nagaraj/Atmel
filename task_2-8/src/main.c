#include <util/delay.h>
#include <stdio.h>
#include <stdlib.h>
#include "ses_adc.h"
#include "ses_display.h"

int main(void) {
    // Initialize ADC and display
    adc_init();
    display_init();

    

    while (1) {
        display_clear();
        // Read ADC values
        uint16_t potiVal = adc_read(ADC_POTI_CH);
        uint16_t lightVal = adc_read(ADC_LIGHT_CH);
        int16_t temp = adc_getTemperature();  // Temperature in tenths of a °C

        display_setCursor(0, 0);
        fprintf(displayout, "Potentiometer : %u", potiVal);

        display_setCursor(0, 1);
        fprintf(displayout, "Light Sensor : %u", lightVal);

        display_setCursor(0, 2);
        fprintf(displayout, "Temperature  : %d.%dC", temp / 10, abs(temp % 10)); // handles negative temps too

        display_update();  // Refresh display

        _delay_ms(500);  // Wait 500 ms

    }
}
