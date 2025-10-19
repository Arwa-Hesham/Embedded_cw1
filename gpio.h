#ifndef GPIO_H_
#define GPIO_H_

#include "macros_types.h"
#include <avr/io.h>

/* Function Prototypes */
void PinDirection(uint8_t PortNum, uint8_t PinNum, uint8_t Direction);
void WritePin(uint8_t PortNum, uint8_t PinNum, uint8_t value);
uint8_t ReadPin(uint8_t PortNum, uint8_t PinNum);

#endif /* GPIO_H_ */
