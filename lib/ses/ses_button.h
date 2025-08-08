#ifndef SES_BUTTON_H_
#define SES_BUTTON_H_

/* INCLUDES ******************************************************************/

#include <stdbool.h>

/* FUNCTION PROTOTYPES *******************************************************/

/**
 * Initializes rotary encoder button and pushbutton
 */
void button_initScheduler(void);                  // New no-arg version for scheduler use
void button_init(bool debouncing);

/** 
 * Get the state of the pushbutton.
 */
bool button_isPushButtonPressed(void);

/** 
 * Get the state of the rotary button.
 */
bool button_isRotaryButtonPressed(void);

typedef void (*pButtonCallback)(void);  // Define a function pointer type

void button_setRotaryButtonCallback(pButtonCallback callback);  // Setter for rotary button
void button_setPushButtonCallback(pButtonCallback callback);    // Setter for push button

void button_checkState(void);

#endif /* SES_BUTTON_H_ */
