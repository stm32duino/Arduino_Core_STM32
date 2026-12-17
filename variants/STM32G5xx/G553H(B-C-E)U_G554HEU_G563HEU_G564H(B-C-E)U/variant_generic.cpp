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
#if defined(ARDUINO_GENERIC_G553HBUX) || defined(ARDUINO_GENERIC_G553HCUX) ||\
    defined(ARDUINO_GENERIC_G553HEUX) || defined(ARDUINO_GENERIC_G554HEUX) ||\
    defined(ARDUINO_GENERIC_G563HEUX) || defined(ARDUINO_GENERIC_G564HBUX) ||\
    defined(ARDUINO_GENERIC_G564HCUX) || defined(ARDUINO_GENERIC_G564HEUX)
#include "pins_arduino.h"

// Digital PinName array
const PinName digitalPin[] = {
  PA_0,   // D0/A0
  PA_1,   // D1/A1
  PA_3,   // D2/A2
  PA_4,   // D3/A3
  PA_5,   // D4/A4
  PA_6,   // D5/A5
  PA_7,   // D6/A6
  PA_10,  // D7
  PA_13,  // D8
  PA_14,  // D9
  PA_15,  // D10
  PB_0,   // D11/A7
  PB_1,   // D12/A8
  PB_2,   // D13/A9
  PB_3,   // D14
  PB_4,   // D15
  PB_5,   // D16
  PB_6,   // D17
  PB_7,   // D18
  PB_9,   // D19
  PB_10,  // D20/A10
  PB_13,  // D21/A11
  PC_6,   // D22
  PC_7,   // D23
  PC_11,  // D24
  PC_12,  // D25
  PD_11,  // D26/A12
  PD_12,  // D27/A13
  PG_2,   // D28
  PG_3,   // D29
  PH_0,   // D30/A14
  PH_1    // D31/A15
};

// Analog (Ax) pin number array
const pin_size_t analogInputPin[] = {
  0,  // A0,  PA0
  1,  // A1,  PA1
  2,  // A2,  PA3
  3,  // A3,  PA4
  4,  // A4,  PA5
  5,  // A5,  PA6
  6,  // A6,  PA7
  11, // A7,  PB0
  12, // A8,  PB1
  13, // A9,  PB2
  20, // A10, PB10
  21, // A11, PB13
  26, // A12, PD11
  27, // A13, PD12
  30, // A14, PH0
  31  // A15, PH1
};

#endif /* ARDUINO_GENERIC_* */
