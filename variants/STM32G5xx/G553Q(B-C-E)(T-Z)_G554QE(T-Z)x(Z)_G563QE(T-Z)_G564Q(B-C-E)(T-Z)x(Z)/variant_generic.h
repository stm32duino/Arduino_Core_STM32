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
#define PA0                     PIN_A0
#define PA1                     PIN_A1
#define PA2                     PIN_A2
#define PA3                     PIN_A3
#define PA4                     PIN_A4
#define PA5                     PIN_A5
#define PA6                     PIN_A6
#define PA7                     PIN_A7
#define PA8                     8
#define PA9                     9
#define PA10                    10
#define PA11                    11
#define PA12                    12
#define PA13                    13
#define PA14                    14
#define PA15                    15
#define PB0                     PIN_A8
#define PB1                     PIN_A9
#define PB2                     PIN_A10
#define PB3                     19
#define PB4                     20
#define PB5                     21
#define PB6                     22
#define PB7                     23
#define PB9                     24
#define PB10                    PIN_A11
#define PB11                    PIN_A12
#define PB12                    PIN_A13
#define PB13                    PIN_A14
#define PB14                    PIN_A15
#define PB15                    PIN_A16
#define PC0                     PIN_A17
#define PC1                     PIN_A18
#define PC2                     PIN_A19
#define PC3                     PIN_A20
#define PC4                     PIN_A21
#define PC5                     PIN_A22
#define PC6                     37
#define PC7                     38
#define PC8                     39
#define PC9                     40
#define PC10                    41
#define PC11                    42
#define PC12                    43
#define PC13                    44
#define PC14                    45
#define PC15                    46
#define PD0                     47
#define PD1                     48
#define PD2                     49
#define PD3                     50
#define PD4                     51
#define PD5                     52
#define PD6                     53
#define PD7                     54
#define PD8                     PIN_A23
#define PD9                     PIN_A24
#define PD10                    PIN_A25
#define PD11                    PIN_A26
#define PD12                    PIN_A27
#define PD13                    PIN_A28
#define PD14                    PIN_A29
#define PD15                    62
#define PE2                     63
#define PE3                     64
#define PE4                     65
#define PE5                     66
#define PE6                     67
#define PE7                     68
#define PE8                     69
#define PE9                     70
#define PE10                    PIN_A30
#define PE11                    72
#define PE12                    PIN_A31
#define PE13                    PIN_A32
#define PE14                    PIN_A33
#define PE15                    PIN_A34
#define PF0                     77
#define PF2                     78
#define PF3                     79
#define PF4                     80
#define PF7                     81
#define PF8                     82
#define PF9                     83
#define PF10                    84
#define PF11                    85
#define PF12                    86
#define PF13                    PIN_A35
#define PF14                    88
#define PF15                    PIN_A36
#define PG2                     90
#define PG3                     91
#define PG4                     92
#define PG5                     93
#define PG9                     94
#define PG10                    95
#define PG11                    96
#define PG12                    97
#define PG13                    98
#define PG14                    99
#define PH0                     PIN_A37
#define PH1                     PIN_A38
#define PH5                     102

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
#define PC5_ALT1                (PC5  | ALT1)
#define PC6_ALT1                (PC6  | ALT1)
#define PC7_ALT1                (PC7  | ALT1)
#define PC8_ALT1                (PC8  | ALT1)
#define PC8_ALT2                (PC8  | ALT2)
#define PC8_ALT3                (PC8  | ALT3)
#define PC9_ALT1                (PC9  | ALT1)
#define PC10_ALT1               (PC10 | ALT1)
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
#define PD3_ALT1                (PD3  | ALT1)
#define PD4_ALT1                (PD4  | ALT1)
#define PD6_ALT1                (PD6  | ALT1)
#define PD7_ALT1                (PD7  | ALT1)
#define PD9_ALT1                (PD9  | ALT1)
#define PD15_ALT1               (PD15 | ALT1)
#define PE2_ALT1                (PE2  | ALT1)
#define PE2_ALT2                (PE2  | ALT2)
#define PE2_ALT3                (PE2  | ALT3)
#define PE3_ALT1                (PE3  | ALT1)
#define PE4_ALT1                (PE4  | ALT1)
#define PE5_ALT1                (PE5  | ALT1)
#define PE6_ALT1                (PE6  | ALT1)
#define PE8_ALT1                (PE8  | ALT1)
#define PE8_ALT2                (PE8  | ALT2)
#define PF2_ALT1                (PF2  | ALT1)
#define PF2_ALT2                (PF2  | ALT2)
#define PF2_ALT3                (PF2  | ALT3)
#define PF4_ALT1                (PF4  | ALT1)
#define PF7_ALT1                (PF7  | ALT1)
#define PF8_ALT1                (PF8  | ALT1)
#define PF9_ALT1                (PF9  | ALT1)
#define PF9_ALT2                (PF9  | ALT2)
#define PF10_ALT1               (PF10 | ALT1)
#define PF12_ALT1               (PF12 | ALT1)
#define PF14_ALT1               (PF14 | ALT1)
#define PF15_ALT1               (PF15 | ALT1)
#define PG9_ALT1                (PG9  | ALT1)
#define PG10_ALT1               (PG10 | ALT1)
#define PG11_ALT1               (PG11 | ALT1)
#define PG11_ALT2               (PG11 | ALT2)
#define PG12_ALT1               (PG12 | ALT1)
#define PH0_ALT1                (PH0  | ALT1)
#define PH0_ALT2                (PH0  | ALT2)
#define PH0_ALT3                (PH0  | ALT3)
#define PH1_ALT1                (PH1  | ALT1)
#define PH5_ALT1                (PH5  | ALT1)

#define NUM_DIGITAL_PINS        103
#define NUM_ANALOG_INPUTS       39

// On-board LED pin number
#ifndef LED_BUILTIN
  #define LED_BUILTIN           PNUM_NOT_DEFINED
#endif

// On-board user button
#ifndef USER_BTN
  #define USER_BTN              PNUM_NOT_DEFINED
#endif

// SPI definitions
#ifndef PIN_SPI_SS
  #define PIN_SPI_SS            PB12
#endif
#ifndef PIN_SPI_SS1
  #define PIN_SPI_SS1           PC13
#endif
#ifndef PIN_SPI_SS2
  #define PIN_SPI_SS2           PD15
#endif
#ifndef PIN_SPI_SS3
  #define PIN_SPI_SS3           PF10
#endif
#ifndef PIN_SPI_MOSI
  #define PIN_SPI_MOSI          PA12
#endif
#ifndef PIN_SPI_MISO
  #define PIN_SPI_MISO          PA11
#endif
#ifndef PIN_SPI_SCK
  #define PIN_SPI_SCK           PB13
#endif

// I2C definitions
#ifndef PIN_WIRE_SDA
  #define PIN_WIRE_SDA          PA12
#endif
#ifndef PIN_WIRE_SCL
  #define PIN_WIRE_SCL          PA11
#endif

// I3C definitions
#ifndef PIN_I3C_SDA
  #define PIN_I3C_SDA           PA12
#endif
#ifndef PIN_I3C_SCL
  #define PIN_I3C_SCL           PA11
#endif

// Timer Definitions
// Use TIM6/TIM7 when possible as servo and tone don't need GPIO output pin
#ifndef TIMER_TONE
  #define TIMER_TONE            TIM10
#endif
#ifndef TIMER_SERVO
  #define TIMER_SERVO           TIM11
#endif

// UART Definitions
#ifndef SERIAL_UART_INSTANCE
  #define SERIAL_UART_INSTANCE  4
#endif

// Default pin used for generic 'Serial' instance
// Mandatory for Firmata
#ifndef PIN_SERIAL_RX
  #define PIN_SERIAL_RX         PA1
#endif
#ifndef PIN_SERIAL_TX
  #define PIN_SERIAL_TX         PA0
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
