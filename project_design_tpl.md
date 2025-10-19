# Detailed Design Document

| **Author**              | `Arwa Hesham Abo-Elamayem`                           |
|:------------------------|:-----------------------------------------------------|
| **Status**              | `Approved                 `                          |
| **Version**             | `1.0`                                                |
| **Date**                | `17/10/2025`                                         |

## 1.1 Introduction

This document describes the detailed design and implementation of a bidirectional UART communication system using an ATmega328P microcontroller (Arduino Uno).
The project establishes serial communication between the microcontroller and a PC terminal, enabling the exchange of data commands and status messages. Through this setup, users can control an LED and monitor the state of a push button in real time.

### 1.2 Purpose

The main objective of this project is to demonstrate two-way asynchronous serial communication (UART) between embedded hardware and a computer system,by using a simple LED and button interface, the design illustrates how embedded devices can communicate with higher-level systems 

### 1.3 Scope

This project focuses on designing and implementing a simple embedded system that demonstrates data acquisition and control using UART communication. The system allows the user to control an LED and monitor a push button through serial communication between a microcontroller (ATmega328P) and a PC.

The main objectives include:

Sending the button’s status (pressed/released) to the PC via UART.

Receiving UART commands (led_on, led_off) from the PC to toggle the LED state.

Ensuring reliable communication and real-time response between hardware and software components.

## Architectural Overview

The system is organized into a three-layer architecture that separates the main application logic from the hardware control and low-level drivers.
```plantuml

@startuml
title 3-Layer Software Architecture

rectangle "Application Layer" #orange {
  component "main.c" as Main
}

rectangle "HAL Layer" #lightyellow {
  component "UART.c" as UART
  component "Button.c" as Button
  component "LED.c" as LED
}

rectangle "MCAL Layer" #skyblue {
  component "GPIO.c" as GPIO
}

Main --> Button : Read Button State
Main --> UART : Send/Receive Data
Main --> LED : Toggle LED

Button --> GPIO : Read Pin
LED --> GPIO : Write Pin
UART --> GPIO : TX/RX Pins
@enduml


```

### Assumptions & Constraints

The system operates at a clock frequency of 16 MHz.
UART is configured for 9600 baud, 8 data bits, 1 stop bit, no parity

```plantuml
@startuml
title Assumptions & Constraints Flowchart

start

:Power ON System;
:Initialize MCU (Clock = 16 MHz);
:Configure UART (Baud Rate = 9600, 8N1);

if (Serial Connection Established?) then (Yes)
  :Proceed with Communication Setup;
else (No)
  :Wait for Serial Connection;
  :Retry Initialization;
endif

if (Baud Rate Stable?) then (Yes)
  :Enable LED and Button Modules;
else (No)
  :Reconfigure UART Parameters;
endif

if (Button Input Stable?) then (Yes)
  :Read Button State (Debounce 50 ms);
else (No)
  :Ignore Input and Retry;
endif

if (Received Command Valid?) then (Yes)
  :Execute LED Control Action;
else (No)
  :Send "Unknown Command" via UART;
endif

:Loop System Execution;

stop
@enduml
```

## Functional Description
| Functionality         |          Description                 |
|-----------------------|--------------------------------------|
|LED Control via UART   |The PC terminal sends text commands (led_on, led_off) that toggle the LED’s state on the microcontroller. The system sends acknowledgment messages back.         |
|Button State Feedback  | The system continuously monitors the button state and transmits status messages (Button Pressed, Button Released) when changes are detected.    |
|Serial Communication   | Data is transmitted as ASCII strings over UART at 9600 baud, ensuring compatibility with standard serial monitors. |
|System Initialization  | All I/O modules (UART, GPIO, LED, and Button) are initialized during startup, followed by a system ready message over UART.|

## Implementation of the Module
| Component / Module | Description                 |
|-----------|--------------------------------------|
| UART Module | Handles serial communication between the microcontroller and PC. It sends messages such as “Button Pressed” or “Button Released” and receives commands like “led_on” or “led_off” to control the LED.      |
| LED Module    | Initializes the LED pin and manages its ON/OFF states according to UART commands received from the serial monitor.        |
| Button Module    |Continuously monitors the push button input and detects state changes. Sends status messages through UART when the button is pressed or released. |
|Main Application| Integrates all modules. Initializes UART, LED, and Button modules, then enters a continuous loop that checks the button state, processes UART input, and updates the LED output in real time.|
## Integration and Configuration
### Static Files
|File name|	Contents|
|--------------|-----------|
|main.ino|	Main application file that integrates all modules and controls program flow.|
|uart.ino|	UART source file that handles serial data transmission and reception.|
|uart.h	|UART header file that defines UART functions and configuration.|
|gpio.ino|	GPIO source file for controlling digital input/output pins.|
|gpio.h	|GPIO header file that declares GPIO-related functions and macros.|
|button.ino|	Button source file for reading and processing button states.|
|button.h|	Button header file that provides function prototypes for button handling.|
|led.ino|	LED source file for controlling LED operations.|
|led.h|	LED header file defining LED control functions and constants.|

### Include Structure
```plantuml
@startuml
title UART Button Control System - Module Relationship Diagram

package "UART Button Control System" {

  package "Application Layer" #lightyellow {
    [main.ino]
  }

  package "Drivers Layer" #lightblue {
    [uart.ino]
    [gpio.ino]
    [button.ino]
    [led.ino]
  }

  package "Header Files " #lightgreen {
    [uart.h]
    [gpio.h]
    [button.h]
    [led.h]
    [common_macros.h]
  }

  '--- Application Dependencies ---'
  [main.ino] --> [uart.h]
  [main.ino] --> [gpio.h]
  [main.ino] --> [button.h]
  [main.ino] --> [led.h]

  '--- Driver Dependencies ---'
  [uart.ino] --> [uart.h]
  [gpio.ino] --> [gpio.h]
  [button.ino] --> [button.h]
  [led.ino] --> [led.h]

  '--- Common Macros Dependencies ---'
  [uart.h] --> [common_macros.h]
  [gpio.h] --> [common_macros.h]
  [button.h] --> [common_macros.h]
  [led.h] --> [common_macros.h]

  note top of [main.ino]
    Main application controls all modules
    and integrates UART and button functionality.
  end note

  note bottom of [common_macros.h]
    Contains shared constants, macros, and type definitions
    used by all header files for consistency.
  end note
}
@enduml


```

### Configuration

| **Name**           | **Value Range**   | **Description** |
|---------------------|------------------|-----------------|
| Debounce Delay      | 50 ms            | Software delay to prevent false button triggers. |
| LED Pin             | Pin 3 (PORTD3)   | Digital output pin controlling the LED. |
| Button Pin          | Pin 5 (PORTD5)   | Digital input pin connected to the push button. |
| Microcontroller     | ATmega328P       | Target MCU used for implementation. |
| System Clock        | 16 MHz           | Operating frequency of the MCU. |
| UART Baud Rate      | 9600 bps         | Communication speed for UART. |