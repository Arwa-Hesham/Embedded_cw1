#include "gpio.h"
#include <avr/io.h>
#include "led.h"


void LedInit(void)
{
   PinDirection(3, 2, 1);
}

void LedON(void)
{
    WritePin(3, 2, 1);
}

void LedOFF(void)
{
    WritePin(3, 2,0);
}