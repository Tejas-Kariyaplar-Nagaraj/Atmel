#include <avr/io.h>
#include <avr/interrupt.h>
#include <stddef.h>
#include "ses_button.h"

static volatile pButtonCallback rotaryButtonCallback = NULL;
static volatile pButtonCallback pushButtonCallback = NULL;


#define BUTTON_PORT PORTB
#define BUTTON_DDR DDRB
#define BUTTON_PIN PINB
#define ROTARY_BUTTON_BIT 5
#define PUSH_BUTTON_BIT 4

#define BUTTON_NUM_DEBOUNCE_CHECKS 5
#define BUTTON_DEBOUNCE_POS_PUSHBUTTON 0x01      // Bit 0
#define BUTTON_DEBOUNCE_POS_ROTARYBUTTON 0x02    // Bit 1




bool button_isPushButtonPressed(void){
    // Active low: return true if pressed
    uint8_t pinState = BUTTON_PIN & (1 << PUSH_BUTTON_BIT);
    return (pinState==0);
}

bool button_isRotaryButtonPressed(void){
    // Active low: return true if pressed
    uint8_t pinState = BUTTON_PIN & (1 << ROTARY_BUTTON_BIT);
    return (pinState==0);
}

ISR(PCINT0_vect){
    static uint8_t LastState= 0xFF;
    uint8_t CurrentState= BUTTON_PIN &((1<<ROTARY_BUTTON_BIT)|(1<< PUSH_BUTTON_BIT));
    uint8_t changed= LastState ^ CurrentState;

    if(changed&(1<<ROTARY_BUTTON_BIT)){
        if(!(CurrentState & (1<< ROTARY_BUTTON_BIT)) && rotaryButtonCallback ){
            rotaryButtonCallback();
        }
    }

    if(changed & (1<< PUSH_BUTTON_BIT)){
        if(!(CurrentState &(1<<PUSH_BUTTON_BIT))&& pushButtonCallback)
        {
            pushButtonCallback();
        }
    }

    LastState = CurrentState;
}
void button_setRotaryButtonCallback(pButtonCallback callback) {
    rotaryButtonCallback = callback;
}

void button_setPushButtonCallback(pButtonCallback callback) {
    pushButtonCallback = callback;
}

void button_checkState() {
    static uint8_t state[BUTTON_NUM_DEBOUNCE_CHECKS] = { 0 };  // Ring buffer for states
    static uint8_t index = 0;                     // Current index in ring buffer
    static uint8_t debouncedState = 0;            // Final clean state
    uint8_t lastDebouncedState = debouncedState;  // To check transitions

    // Step 1: Read current state of buttons
    state[index] = 0;
    if (button_isPushButtonPressed()) {
        state[index] |= BUTTON_DEBOUNCE_POS_PUSHBUTTON;
    }
    if (button_isRotaryButtonPressed()) {
        state[index] |= BUTTON_DEBOUNCE_POS_ROTARYBUTTON;
    }

    // Step 2: Move index in ring buffer
    index++;
    if (index == BUTTON_NUM_DEBOUNCE_CHECKS) {
        index = 0;
    }

    // Step 3: Check if all readings agree
    uint8_t j = 0xFF;
    for (uint8_t i = 0; i < BUTTON_NUM_DEBOUNCE_CHECKS; i++) {
        j &= state[i];
    }
    debouncedState = j;

    // Call callbacks only on new press (not release)
    if ((debouncedState & BUTTON_DEBOUNCE_POS_PUSHBUTTON) &&
        !(lastDebouncedState & BUTTON_DEBOUNCE_POS_PUSHBUTTON) &&
        pushButtonCallback) {
        pushButtonCallback();
    }

    if ((debouncedState & BUTTON_DEBOUNCE_POS_ROTARYBUTTON) &&
        !(lastDebouncedState & BUTTON_DEBOUNCE_POS_ROTARYBUTTON) &&
        rotaryButtonCallback) {
        rotaryButtonCallback();
    }
}

void button_initScheduler(){
     // Set buttons as inputs
    BUTTON_DDR &= ~(1 << ROTARY_BUTTON_BIT);
    BUTTON_DDR &= ~(1 << PUSH_BUTTON_BIT);

    // Enable pull-up resistors
    BUTTON_PORT |= (1 << ROTARY_BUTTON_BIT);
    BUTTON_PORT |= (1 << PUSH_BUTTON_BIT);
}

void button_init(bool debouncing) {
    // Set buttons as inputs
    BUTTON_DDR &= ~(1 << ROTARY_BUTTON_BIT);
    BUTTON_DDR &= ~(1 << PUSH_BUTTON_BIT);

    // Enable pull-up resistors
    BUTTON_PORT |= (1 << ROTARY_BUTTON_BIT);
    BUTTON_PORT |= (1 << PUSH_BUTTON_BIT);

    if (debouncing) {
        timer1_setCallback(button_checkState);
        timer1_start();
    } else {
        PCICR |= (1 << PCIE0);  // Enable pin change interrupt group 0
        PCMSK0 |= (1 << ROTARY_BUTTON_BIT);
        PCMSK0 |= (1 << PUSH_BUTTON_BIT);
    }
}