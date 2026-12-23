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
#if defined(ARDUINO_GENERIC_G553MBZX) || defined(ARDUINO_GENERIC_G553MCZX) ||\
    defined(ARDUINO_GENERIC_G553MEZX) || defined(ARDUINO_GENERIC_G554MEZX) ||\
    defined(ARDUINO_GENERIC_G563MEZX) || defined(ARDUINO_GENERIC_G564MBZX) ||\
    defined(ARDUINO_GENERIC_G564MCZX) || defined(ARDUINO_GENERIC_G564MEZX)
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
  PC_0,   // D31/A17
  PC_1,   // D32/A18
  PC_2,   // D33/A19
  PC_3,   // D34/A20
  PC_4,   // D35/A21
  PC_5,   // D36/A22
  PC_6,   // D37
  PC_7,   // D38
  PC_8,   // D39
  PC_9,   // D40
  PC_11,  // D41
  PC_12,  // D42
  PC_13,  // D43
  PC_14,  // D44
  PC_15,  // D45
  PD_8,   // D46/A23
  PD_9,   // D47/A24
  PD_10,  // D48/A25
  PD_11,  // D49/A26
  PD_12,  // D50/A27
  PD_13,  // D51/A28
  PE_2,   // D52
  PE_7,   // D53
  PE_13,  // D54/A29
  PE_14,  // D55/A30
  PE_15,  // D56/A31
  PF_2,   // D57
  PF_4,   // D58
  PF_7,   // D59
  PF_9,   // D60
  PF_10,  // D61
  PF_15,  // D62/A32
  PG_2,   // D63
  PG_3,   // D64
  PH_0,   // D65/A33
  PH_1    // D66/A34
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
  31, // A17, PC0
  32, // A18, PC1
  33, // A19, PC2
  34, // A20, PC3
  35, // A21, PC4
  36, // A22, PC5
  46, // A23, PD8
  47, // A24, PD9
  48, // A25, PD10
  49, // A26, PD11
  50, // A27, PD12
  51, // A28, PD13
  54, // A29, PE13
  55, // A30, PE14
  56, // A31, PE15
  62, // A32, PF15
  65, // A33, PH0
  66  // A34, PH1
};

#endif /* ARDUINO_GENERIC_* */
