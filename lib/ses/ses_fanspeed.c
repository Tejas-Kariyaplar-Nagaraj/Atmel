#include "ses_fanspeed.h"
#include "ses_led.h"
#include "ses_timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>


#define EDGES_PER_REVOLUTION 2
#define TIMER1_PRESCALER 1024
#define FREQ_HZ 1  // 1 Hz = 1 sec
#define FILTER_SIZE 5  // Can be tuned

static volatile uint16_t edgeCount = 0;
static volatile uint16_t fanRpm = 0;
static uint16_t speedBuffer[FILTER_SIZE];
static uint8_t bufferIndex = 0;


static void countEdgesEverySecond(void) {
    uint16_t edges = edgeCount;
    edgeCount = 0;

    if (edges == 0) {
        fanRpm = 0;
        led_redOn();
    } else {
        fanRpm = (edges * 60) / EDGES_PER_REVOLUTION;
        led_redOff();
    }
    // Store in filter buffer
    speedBuffer[bufferIndex] = fanRpm;
    bufferIndex = (bufferIndex + 1) % FILTER_SIZE;
}

void fanspeed_init(void){
    //config PE6 as input
    DDRE &= ~(1<<PE6);
    PORTE &= ~(1<< PE6); // Disable Pull-up

    // Configure INT6 to trigger on rising edge
    EICRB |= (1 << ISC61) | (1 << ISC60); // Rising edge
    EIFR |= (1 << INTF6);  // Clear interrupt flag
    EIMSK |= (1 << INT6);  // Enable INT6

    timer1_setCallback(countEdgesEverySecond);

    // Configure Timer1 in CTC mode to trigger every 1 second
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10);  // CTC mode, Prescaler 1024
    OCR1A = (uint16_t)(F_CPU / ((uint32_t)TIMER1_PRESCALER * FREQ_HZ)) - 1;

    TIMSK1 |= (1 << OCIE1A); // Enable compare match interrupt
    TIFR1 |= (1 << OCF1A);   // Clear interrupt flag
}



ISR(INT6_vect){

    edgeCount++;
    led_yellowToggle();

}




uint16_t fanspeed_getRecent(void){
    return fanRpm;
}

/***Variant A: Frequency Counting***
 * It's simpler, gives steady update per second

INT6 ISR: Counts rising edges (2 per fan revolution).

Timer1 ISR (every 1s):

Converts edge count to RPM (RPM = edgeCount × 30).

If no edges → RPM = 0, Red LED turns on.*/

uint16_t fanspeed_getFiltered(void) {
    uint16_t sorted[FILTER_SIZE];

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        for (uint8_t i = 0; i < FILTER_SIZE; i++) {
            sorted[i] = speedBuffer[i];
        }
    }

    // Bubble sort
    for (uint8_t i = 0; i < FILTER_SIZE - 1; i++) {
        for (uint8_t j = i + 1; j < FILTER_SIZE; j++) {
            if (sorted[j] < sorted[i]) {
                uint16_t tmp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = tmp;
            }
        }
    }

    return sorted[FILTER_SIZE / 2];
}