#include <avr/io.h>
#include "gpio.h"


void PinDirection(uint8_t PortNum, uint8_t PinNum, uint8_t Direction)
{
	if(Direction == 1)
	{
	  switch(PortNum)
	  {
	    case 1:
	  	  SetBit(DDRB,PinNum);
	  	  break;
  
	    case 2:
	  	  SetBit(DDRC,PinNum);
	  	  break;
  
	    case 3:
	      SetBit(DDRD,PinNum);
	  	  break;
		}
	}
	else
	{
		switch(PortNum)
	  {
	  case 1:
	  	ClearBit(DDRB,PinNum);
	    break;
  
	  case 2:
	    ClearBit(DDRC,PinNum);
	  	break;
  
	  case 3:
	    ClearBit(DDRD,PinNum);
	  	break;
		}
	}
}

void WritePin(uint8_t PortNum, uint8_t PinNum, uint8_t value)
{

   	if(value == 1)
    {
    	switch(PortNum)
    	{
    	case 1:
    		SetBit(PORTB,PinNum);
    		break;
    	case 2:
    		SetBit(PORTC,PinNum);
    		break;
    	case 3:
    		SetBit(PORTD,PinNum);
    		break;
    	}
    }
    else
    {
    	switch(PortNum)
    	{
    	case 1:
    		ClearBit(PORTB,PinNum);
    		break;
    	case 2:
    		ClearBit(PORTC,PinNum);
    		break;
    	case 3:
    		ClearBit(PORTD,PinNum);
    		break;
    	}
    }
}


uint8_t ReadPin(uint8_t PortNum, uint8_t PinNum)
{
  uint8 PinValue = 0;
	switch(PortNum)
	{
	  case 1:
		  if(BitIsSet(PINB,PinNum))
	  	{
	  		PinValue = 1;
	  	}
	  	else
	  	{
	  		PinValue = 0;
	  	}
	  	break;
	  case 2:
	  	if(BitIsSet(PINC,PinNum))
	    	{
	    		PinValue = 1;
	    	}
	    	else
	    	{
	    		PinValue = 0;
	    	}
	    	break;
	    case 3:
	    	if(BitIsSet(PIND,PinNum))
	    	{
	    		PinValue = 1;
	    	}
	    	else
	    	{
	    		PinValue = 0;
	    	}
	    	break;
	}
    return PinValue;
}
