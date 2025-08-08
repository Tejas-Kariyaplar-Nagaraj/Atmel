#ifndef SES_FANSPEED_H_
#define SES_FANSPEED_H_

#include <stdint.h>

/**
 * Initializes fan speed measurement.
 * - Enables INT6 (PE6) for tacho input
 * - Sets up Timer1 to compute fan speed every second
 */
void fanspeed_init(void);

/**
 * Returns the most recently calculated fan speed in RPM.
 * If the fan has stopped, this will return 0.
 */
uint16_t fanspeed_getRecent(void);

uint16_t fanspeed_getFiltered(void);

#endif /* SES_FANSPEED_H_ */