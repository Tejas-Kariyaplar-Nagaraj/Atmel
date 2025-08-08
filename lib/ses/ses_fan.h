#ifndef SES_FAN_H_
#define SES_FAN_H_

#include<stdint.h>

void fan_init(void);
void fan_enable(void);
void fan_disable(void);
void fan_setDutyCycle(uint8_t dc);

#endif /* SES_FAN_H_ */