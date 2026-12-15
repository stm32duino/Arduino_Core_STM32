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
#if defined(ARDUINO_GENERIC_G553CBTX) || defined(ARDUINO_GENERIC_G553CCTX) ||\
    defined(ARDUINO_GENERIC_G553CETX) || defined(ARDUINO_GENERIC_G554CETX) ||\
    defined(ARDUINO_GENERIC_G554CETXZ) || defined(ARDUINO_GENERIC_G563CETX) ||\
    defined(ARDUINO_GENERIC_G564CBTX) || defined(ARDUINO_GENERIC_G564CBTXZ) ||\
    defined(ARDUINO_GENERIC_G564CCTX) || defined(ARDUINO_GENERIC_G564CCTXZ) ||\
    defined(ARDUINO_GENERIC_G564CETX) || defined(ARDUINO_GENERIC_G564CETXZ)
#include "pins_arduino.h"

// Digital PinName array
const PinName digitalPin[] = {
  PA_0,   // D0/A0
  PA_1,   // D1/A1
  PA_2,   // D2/A2
  PA_3,   // D3/A3
  PA_4,   // D4/A4
  PA_5,   // D5/A5
  PA_6,   // D6/A6
  PA_7,   // D7/A7
  PA_8,   // D8
  PA_9,   // D9
  PA_10,  // D10
  PA_11,  // D11
  PA_12,  // D12
  PA_13,  // D13
  PA_14,  // D14
  PA_15,  // D15
  PB_0,   // D16/A8
  PB_1,   // D17/A9
  PB_2,   // D18/A10
  PB_3,   // D19
  PB_4,   // D20
  PB_5,   // D21
  PB_6,   // D22
  PB_7,   // D23
  PB_9,   // D24
  PB_10,  // D25/A11
  PB_11,  // D26/A12
  PB_12,  // D27/A13
  PB_13,  // D28/A14
  PB_14,  // D29/A15
  PB_15,  // D30/A16
  PC_13,  // D31
  PH_0,   // D32/A17
  PH_1    // D33/A18
};

// Analog (Ax) pin number array
const pin_size_t analogInputPin[] = {
  0,  // A0,  PA0
  1,  // A1,  PA1
  2,  // A2,  PA2
  3,  // A3,  PA3
  4,  // A4,  PA4
  5,  // A5,  PA5
  6,  // A6,  PA6
  7,  // A7,  PA7
  16, // A8,  PB0
  17, // A9,  PB1
  18, // A10, PB2
  25, // A11, PB10
  26, // A12, PB11
  27, // A13, PB12
  28, // A14, PB13
  29, // A15, PB14
  30, // A16, PB15
  32, // A17, PH0
  33  // A18, PH1
};

#endif /* ARDUINO_GENERIC_* */
