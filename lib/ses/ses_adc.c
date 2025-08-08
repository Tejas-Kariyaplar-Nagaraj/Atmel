# include "ses_adc.h"
#include <avr/io.h>
#include <util/delay.h>


#define ADC_TEMP_RAW_LOW    855  // Raw ADC value at 10°C
#define ADC_TEMP_RAW_HIGH   551   // Raw ADC value at 30°C
#define ADC_TEMP_LOW        100   // 10.0 °C in tenths
#define ADC_TEMP_HIGH       300   // 30.0 °C in tenths


void adc_init(void){
    
    DDRF &= ~((1 << PF0) | (1 << PF6) | (1 << PF7));
    PORTF &= ~((1 << PF0) | (1 << PF6) | (1 << PF7));

    PRR0 &= ~(1 << PRADC); // Disable pull-ups

    ADMUX = (0 << REFS1) | (1 << REFS0);  // AREF as reference
    ADMUX &= ~(1 << ADLAR);

    ADCSRA = (1 << ADEN) | (ADC_PRESCALE & 0x07);
}

uint16_t adc_read(uint8_t adc_channel){
    if (adc_channel != ADC_LIGHT_CH && adc_channel != ADC_POTI_CH && adc_channel != ADC_TEMP_CH) 
        return ADC_INVALID_CHANNEL; // input not valid

    ADMUX = (ADMUX & 0xF0) | (adc_channel & 0x0F); // set correct channel
    ADCSRA |= (1 << ADSC);                         // start conversion

    while (ADCSRA & (1 << ADSC));                  // wait for conversion

    return ADC;
}

int16_t adc_getTemperature(void){
    int32_t adc = adc_read(ADC_TEMP_CH);
    return (int16_t)(((adc - ADC_TEMP_RAW_LOW)*(ADC_TEMP_HIGH - ADC_TEMP_LOW))/(ADC_TEMP_RAW_HIGH - ADC_TEMP_RAW_LOW)) + ADC_TEMP_LOW;
}


/**
 * Converts raw ADC value from the temperature sensor into temperature in tenths of degrees Celsius.
 *
 * The temperature sensor is an NTC thermistor configured in a voltage divider with a fixed resistor (Rp = 15kΩ).
 * The thermistor has nominal resistance RN = 10kΩ at 25°C and a Beta constant B = 3435K.
 *
 * The analog voltage at the ADC input is computed using the voltage divider rule:
 *     U_ADC7 = Vcc * (RT / (RT + Rp))
 *
 * The resistance of the thermistor can be found using the rearranged voltage divider:
 *     RT = Rp * U_ADC7 / (Vcc - U_ADC7)
 *
 * The temperature in Kelvin is calculated using:
 *     T = B * T0 / (B + ln(RT / RN) * T0)
 *     where T0 = 298.15K (25°C), B = 3435K, RN = 10kΩ
 *
 * However, this formula involves floating-point and logarithmic operations, which are expensive for microcontrollers.
 *
 * Instead, we use linear interpolation between two known reference temperatures (10°C and 30°C)
 * and their corresponding raw ADC values:
 *
 *     T = (adc_raw - RAW_LOW) * (TEMP_HIGH - TEMP_LOW) / (RAW_HIGH - RAW_LOW) + TEMP_LOW
 *
 * Where:
 *     - RAW_LOW  = ADC value at 10°C  ≈ 565
 *     - RAW_HIGH = ADC value at 30°C  ≈ 365
 *     - TEMP_LOW  = 100 (10.0 °C in tenths)
 *     - TEMP_HIGH = 300 (30.0 °C in tenths)
 *
 * This gives a good approximation in the 10°C–30°C range and avoids floating-point math.
 */



