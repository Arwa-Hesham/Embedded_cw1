#include <avr/io.h>
#include "gpio.h"



/*Configures the UART baud rate registers */
void UartSetBaudRate(unsigned short BuadRate)
{
  unsigned short UBBR = ( (F_CPU / 16) /  BuadRate ) - 1;
  UBRR0L = (UBBR & 0xFF);
  UBRR0H = (( UBBR >> 8 ) & 0xFF);
 
  return;
}


/*UART Initialization */
void UartInit(void)
{
  UartSetBaudRate(9600);

  /* Enable USART transmitter/receiver */
  UCSR0B = (1 << TXEN0) | (1 << RXEN0);

  /* 8 data bits, 1 stop bit */
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
	
  return;
}


/*Send Charakter using UART */
void UartSendChar(unsigned char DataByte)
{
   /* Wait until Write buffer is empty*/
   while ( ! (UCSR0A & ( 1 << UDRE0)) );
   UDR0 = DataByte;
   return;
}


/*Read Charakter using UART */
unsigned char UartReadChar(void)
{
    /* Wait until data is received*/
    while ( ! (UCSR0A & ( 1 << RXC0)) );
    return UDR0;
}


/*Send Array of Charakters (String) using UART */
void UartSendString(char DataString[])
{
  int i;
  for (i=0; DataString[i]; i++)
  {
    UartSendChar(DataString[i]);
  }
  return;
}


/*recive Array of Charakters (String) using UART */
void UARTReceiveString(uint8 *Str)
{
    uint8 i = 0U;
    char data;

    /* Receive characters until newline or carriage return */
    do
    {
        data = UartReadChar();
        Str[i] = data;
        i++;

        /* Prevent buffer overflow */
      //  if (i >= (10U - 1U))
       // {
         //   break;
        //}
    } while ((data != '\n') && (data != '\r'));

    /* Replace newline with null terminator */
    Str[i - 1U] = '\0';
}


/*checking if the data is done */
uint8_t UartDataAvaiable (void)
{
    if (UCSR0A & (1 << RXC0))
    {
      return 1;
    }
    else
    {
        return 0;
    }
}