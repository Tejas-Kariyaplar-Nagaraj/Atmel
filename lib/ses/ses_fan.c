#include "ses_fan.h"
#include <avr/io.h>

#define FAN_PORT PORTD
#define FAN_DDR  DDRD
#define FAN_PIN  PD4

void fan_init(void){
    
    FAN_DDR|=(1<<FAN_PIN);
    DDRC |=(1<<PC6);

    PRR1 &= ~(1 << PRTIM3);  // Clear power reduction for Timer3

    TCCR3A = (1 << COM3A1) | (1 << WGM30); //mode 5 
    TCCR3B = (1 << WGM32) | (1 << CS31);   //Prescaler 8
    TCCR3C = 0;

    OCR3A=0;

}

void fan_enable(void) {
    FAN_PORT |=(1 << FAN_PIN); //  enable fan
}

void fan_disable(void) {
    FAN_PORT &=~ (1 << FAN_PIN); //  disable fan
    OCR3A = 0;                  // Safety: stop PWM
}

void fan_setDutyCycle(uint8_t dc) {
    OCR3A = dc; // Set duty cycle (0-255)
}