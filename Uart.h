#ifndef UART_H_
#define UART_H_
#include "macros_types.h"

void UartInit(void);

void UartSetBaudRate(unsigned short BuadRate);

void UartSendChar(unsigned char DataByte);

unsigned char UartReadData();

uint8 UartDataAvaiable(void);

void UARTReceiveString(uint8 *Str);

void UartSendString(char DataString[]);

#endif
