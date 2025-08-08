/* INCLUDES ******************************************************************/
#include "ses_timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/* DEFINES & MACROS **********************************************************/
#define TIMER0_PRESCALER     64
#define TIMER0_COMPARE_VALUE ((F_CPU / (TIMER0_PRESCALER * 1000l)) - 1)   // For 1 ms
#define TIMER1_PRESCALER     64
#define TIMER1_COMPARE_VALUE ((F_CPU / (TIMER1_PRESCALER * 200l)) - 1)    // For 5 ms (200 Hz)


/* GLOBAL VARIABLES *********************************************************/

static volatile pTimerCallback timer0Callback;
static volatile pTimerCallback timer1Callback;


/*FUNCTION DEFINITION ********************************************************/
void timer0_setCallback(pTimerCallback cb) {
	timer0Callback = cb;
}

void timer0_start() {
	TCCR0A = (1 << WGM01);
	TCCR0B = (1 << CS01) | (1 << CS00);   // Prescaler 64

	OCR0A = TIMER0_COMPARE_VALUE;

	TIMSK0 |= (1 << OCIE0A); // Enable interrupt
    TIFR0 |= (1 << OCF0A);   // Clear any pending interrupt flag
}


void timer0_stop() {
    TCCR0B = 0;             // Stop timer
    TIMSK0 &= ~(1 << OCIE0A); // Disable interrupt
}

void timer1_setCallback(pTimerCallback cb) {
	timer1Callback = cb;
}


void timer1_start() {
	TCCR1B |= (1 << WGM12);  // WGM13:0 = 0100 → CTC
    TCCR1B |= (1 << CS11) | (1 << CS10); // Prescaler 64

    OCR1A = TIMER1_COMPARE_VALUE;

    // Enable compare match A interrupt
    TIMSK1 |= (1 << OCIE1A);
    TIFR1 |= (1 << OCF1A); // Clear flag
}


void timer1_stop() {
	TCCR1B = 0;  // Stop timer
    TIMSK1 &= ~(1 << OCIE1A); // Disable interrupt
}

ISR(TIMER0_COMPA_vect) {
	if (timer0Callback != 0) {
        timer0Callback();
    }
}

ISR(TIMER1_COMPA_vect) {
	if (timer1Callback != 0) {
        timer1Callback();
    }
}
