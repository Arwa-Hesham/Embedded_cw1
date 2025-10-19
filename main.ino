/******************************************************************************
 * @file    Main.ino
 * @brief   Handles button status checking and UART-based LED control.
 * @version 1.0
 * @date    17-Oct-2025
 ******************************************************************************/
#include "led.h"
#include "button.h"
#include "Uart.h"
#include <util/delay.h>
/*=============================================================================
 *  Defines
 *============================================================================*/

char ButtonPressed[]  = "Button Pressed\r\n";
char ButtonRressed[] = "Button Released\r\n";
uint8 ButtonState;        // Current button state
uint8 LastButtonState;   // Previous button state
char LedCommand[10];

/*=============================================================================
 *  Function: HandleButtonState
 *  Description:
 *      Checks the button state and Sends status messages via UART.
 *      Use case #1
 *===========================================================================*/
 void HandleButtonState(void)
{
    /* Check current button state */
    ButtonState = ButtonStatus();
    /* Detect button state change */
    if (ButtonState != LastButtonState)
    {
        if (ButtonState)
        {
            UartSendString(ButtonPressed);
        }
        else{
            UartSendString(ButtonRressed);
        }

        LastButtonState = ButtonState;
        
    }
}
 
/*=============================================================================
 *  Function: LedControlUart 
 *  Description:
 *      Control the LED via UART.
 *      Use case #2
 *===========================================================================*/
void LedControlUart(void)
{
    /* Process UART LedCommand if data available */
    if (UartDataAvaiable())
    {
        UARTReceiveString((uint8 *)LedCommand);

        if (strcmp(LedCommand, "led_on") == 0)
        {
            /* Debug output to verify input */
           UartSendString("Received: ");
           UartSendString(LedCommand);
           UartSendString("\r\n");
            LedON();
            UartSendString("LED turned ON\r\n");
        }
        else if (strcmp(LedCommand, "led_off") == 0)
        {
            /* Debug output to verify input */
           UartSendString("Received: ");
           UartSendString(LedCommand);
           UartSendString("\r\n");
            LedOFF();
            UartSendString("LED turned OFF\r\n");
        }
       
    }
   
}

/*=============================================================================
 *  Function: main
 *  Description:
 *      Initializes system peripherals and runs the main control loop.
 *===========================================================================*/
int main() 
{
    /* System and peripheral initialization */
    LedInit();
    ButtonInit();
    UartInit();
    
    /*Pause to establish connection with Serial Monitor*/
    _delay_ms(500);  

    /*Starting the system */
    UartSendString("\r\nSystem Initialized\r\n");
    UartSendString("Send 'led_on' to turn LED ON, 'led_off' to turn LED OFF\r\n");

    uint8_t LastButtonState = ButtonStatus();
    uint8_t ButtonState;
    uint8_t LedCommand;
    /* Main control loop */
 for(;;) {
     HandleButtonState();
     LedControlUart();
 }
  return 0;  
}
