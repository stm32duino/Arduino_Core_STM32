/*
 *******************************************************************************
 * Copyright (c) 2020-2026, STMicroelectronics
 * All rights reserved.
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */
#pragma once

/*----------------------------------------------------------------------------
 *        STM32 pins number
 *----------------------------------------------------------------------------*/
// Arduino connectors
#define PD11                    PIN_A6  // UART4_RX
#define PD12                    PIN_A7  // UART4_TX
#define PC7                     2
#define PB3                     3       // SWO
#define PC12                    4
#define PA10                    5
#define PA9                     6
#define PC6                     7
#define PB6                     8
#define PB15                    PIN_A8
#define PB7                     10      // SB37 ON required (default OFF)
#define PB2                     PIN_A9
#define PC11                    12
#define PG3                     13      // LED
#define PB9                     14
#define PA15                    15
// Arduino analog connector (CN8)
#define PA0                     PIN_A0
#define PA1                     PIN_A1
#define PA5                     PIN_A2
#define PB0                     PIN_A3
#define PB11                    PIN_A4
#define PC1                     PIN_A5
// ST Morpho
// CN7 Left Side
#define PB12                    PIN_A10 // FDCAN_RX
#define PB10                    PIN_A11
#define PA13                    24      // SWDIO
#define PA14                    25      // SWCLK
#define PC13                    26      // USER_BTN
#define PC14                    27      // OSC32_IN
#define PC15                    28      // OSC32_OUT
#define PH0                     PIN_A12 // OSC_IN
#define PH1                     PIN_A13 // OSC_OUT
#define PB14                    PIN_A14
#define PC3                     PIN_A15
// CN7 Right Side
#define PB13                    PIN_A16 // FDCAN_TX
// CN10 Left Side
#define PA8                     34
// CN10 Right Side
#define PE2                     35
#define PC2                     PIN_A17
#define PA12                    37      // USB_FS_P
#define PG2                     38
#define PA11                    39      // USB_FS_N
#define PC0                     PIN_A18
#define PB5                     41
#define PB1                     PIN_A19
#define PB4                     43
#define PA7                     PIN_A20
#define PA6                     PIN_A21
// Not on connectors
#define PA2                     PIN_A22 // VCP_TX
#define PA3                     PIN_A23 // VCP_RX
#define PA4                     PIN_A24 // VBUS_DETECT

// Alternate pins number
#define PA0_ALT1                (PA0  | ALT1)
#define PA0_ALT2                (PA0  | ALT2)
#define PA1_ALT1                (PA1  | ALT1)
#define PA1_ALT2                (PA1  | ALT2)
#define PA1_ALT3                (PA1  | ALT3)
#define PA2_ALT1                (PA2  | ALT1)
#define PA2_ALT2                (PA2  | ALT2)
#define PA3_ALT1                (PA3  | ALT1)
#define PA3_ALT2                (PA3  | ALT2)
#define PA5_ALT1                (PA5  | ALT1)
#define PA5_ALT2                (PA5  | ALT2)
#define PA6_ALT1                (PA6  | ALT1)
#define PA6_ALT2                (PA6  | ALT2)
#define PA7_ALT1                (PA7  | ALT1)
#define PA7_ALT2                (PA7  | ALT2)
#define PA7_ALT3                (PA7  | ALT3)
#define PA8_ALT1                (PA8  | ALT1)
#define PA8_ALT2                (PA8  | ALT2)
#define PA9_ALT1                (PA9  | ALT1)
#define PA10_ALT1               (PA10 | ALT1)
#define PA10_ALT2               (PA10 | ALT2)
#define PA11_ALT1               (PA11 | ALT1)
#define PA11_ALT2               (PA11 | ALT2)
#define PA12_ALT1               (PA12 | ALT1)
#define PA13_ALT1               (PA13 | ALT1)
#define PA14_ALT1               (PA14 | ALT1)
#define PA14_ALT2               (PA14 | ALT2)
#define PA14_ALT3               (PA14 | ALT3)
#define PA15_ALT1               (PA15 | ALT1)
#define PA15_ALT2               (PA15 | ALT2)
#define PB0_ALT1                (PB0  | ALT1)
#define PB0_ALT2                (PB0  | ALT2)
#define PB0_ALT3                (PB0  | ALT3)
#define PB1_ALT1                (PB1  | ALT1)
#define PB1_ALT2                (PB1  | ALT2)
#define PB2_ALT1                (PB2  | ALT1)
#define PB2_ALT2                (PB2  | ALT2)
#define PB3_ALT1                (PB3  | ALT1)
#define PB4_ALT1                (PB4  | ALT1)
#define PB4_ALT2                (PB4  | ALT2)
#define PB4_ALT3                (PB4  | ALT3)
#define PB5_ALT1                (PB5  | ALT1)
#define PB5_ALT2                (PB5  | ALT2)
#define PB6_ALT1                (PB6  | ALT1)
#define PB6_ALT2                (PB6  | ALT2)
#define PB7_ALT1                (PB7  | ALT1)
#define PB7_ALT2                (PB7  | ALT2)
#define PB9_ALT1                (PB9  | ALT1)
#define PB9_ALT2                (PB9  | ALT2)
#define PB9_ALT3                (PB9  | ALT3)
#define PB11_ALT1               (PB11 | ALT1)
#define PB11_ALT2               (PB11 | ALT2)
#define PB12_ALT1               (PB12 | ALT1)
#define PB12_ALT2               (PB12 | ALT2)
#define PB13_ALT1               (PB13 | ALT1)
#define PB13_ALT2               (PB13 | ALT2)
#define PB14_ALT1               (PB14 | ALT1)
#define PB14_ALT2               (PB14 | ALT2)
#define PB15_ALT1               (PB15 | ALT1)
#define PB15_ALT2               (PB15 | ALT2)
#define PC0_ALT1                (PC0  | ALT1)
#define PC1_ALT1                (PC1  | ALT1)
#define PC2_ALT1                (PC2  | ALT1)
#define PC3_ALT1                (PC3  | ALT1)
#define PC6_ALT1                (PC6  | ALT1)
#define PC7_ALT1                (PC7  | ALT1)
#define PC11_ALT1               (PC11 | ALT1)
#define PC11_ALT2               (PC11 | ALT2)
#define PC12_ALT1               (PC12 | ALT1)
#define PC12_ALT2               (PC12 | ALT2)
#define PC13_ALT1               (PC13 | ALT1)
#define PC14_ALT1               (PC14 | ALT1)
#define PC14_ALT2               (PC14 | ALT2)
#define PC14_ALT3               (PC14 | ALT3)
#define PC15_ALT1               (PC15 | ALT1)
#define PC15_ALT2               (PC15 | ALT2)
#define PC15_ALT3               (PC15 | ALT3)
#define PE2_ALT1                (PE2  | ALT1)
#define PE2_ALT2                (PE2  | ALT2)
#define PE2_ALT3                (PE2  | ALT3)
#define PH0_ALT1                (PH0  | ALT1)
#define PH0_ALT2                (PH0  | ALT2)
#define PH0_ALT3                (PH0  | ALT3)
#define PH1_ALT1                (PH1  | ALT1)

#define NUM_DIGITAL_PINS        49
#define NUM_ANALOG_INPUTS       25      // On-board LED pin number
#define LED1                    PG3
#define LED_GREEN               LED1
#ifndef LED_BUILTIN
  #define LED_BUILTIN           LED_GREEN
#endif

// On-board user button
#ifndef USER_BTN
  #define USER_BTN              PC13
#endif

// Timer Definitions
// Use TIM6/TIM7 when possible as servo and tone don't need GPIO output pin
#ifndef TIMER_TONE
  #define TIMER_TONE            TIM6
#endif
#ifndef TIMER_SERVO
  #define TIMER_SERVO           TIM7
#endif

// UART Definitions
#ifndef SERIAL_UART_INSTANCE
  #define SERIAL_UART_INSTANCE  101
#endif

// Default pin used for generic 'Serial' instance
// Mandatory for Firmata
#ifndef PIN_SERIAL_RX
  #define PIN_SERIAL_RX         PA3
#endif
#ifndef PIN_SERIAL_TX
  #define PIN_SERIAL_TX         PA2
#endif

// Extra HAL modules
#if !defined(HAL_DAC_MODULE_DISABLED)
  #define USE_HAL_DAC_MODULE    1U
#endif
#if !defined(HAL_I3C_MODULE_DISABLED)
  #define USE_HAL_I3C_MODULE    1U
#endif
#if !defined(HAL_XSPI_MODULE_DISABLED)
  #define USE_HAL_XSPI_MODULE    1U
#endif

/*----------------------------------------------------------------------------
 *        Arduino objects - C++ only
 *----------------------------------------------------------------------------*/

#ifdef __cplusplus
  // These serial port names are intended to allow libraries and architecture-neutral
  // sketches to automatically default to the correct port name for a particular type
  // of use.  For example, a GPS module would normally connect to SERIAL_PORT_HARDWARE_OPEN,
  // the first hardware serial port whose RX/TX pins are not dedicated to another use.
  //
  // SERIAL_PORT_MONITOR        Port which normally prints to the Arduino Serial Monitor
  //
  // SERIAL_PORT_USBVIRTUAL     Port which is USB virtual serial
  //
  // SERIAL_PORT_LINUXBRIDGE    Port which connects to a Linux system via Bridge library
  //
  // SERIAL_PORT_HARDWARE       Hardware serial port, physical RX & TX pins.
  //
  // SERIAL_PORT_HARDWARE_OPEN  Hardware serial ports which are open for use.  Their RX & TX
  //                            pins are NOT connected to anything by default.
  #ifndef SERIAL_PORT_MONITOR
    #define SERIAL_PORT_MONITOR   Serial
  #endif
  #ifndef SERIAL_PORT_HARDWARE
    #define SERIAL_PORT_HARDWARE  Serial
  #endif
#endif
