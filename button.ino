#include "gpio.h"
#include <avr/io.h>
#include <util/delay.h>
#include "button.h"


void ButtonInit(void)
{
  PinDirection(3, 4, 0);
}


uint8_t ButtonStatus(void)
{
  static uint8_t LastState = 0;
  uint8_t CurrentState =  ReadPin(3, 4);

  if (CurrentState != LastState)
  {
    _delay_ms(15);
    CurrentState =  ReadPin(3, 4); 
  }
  LastState = CurrentState;
  return CurrentState;
}
