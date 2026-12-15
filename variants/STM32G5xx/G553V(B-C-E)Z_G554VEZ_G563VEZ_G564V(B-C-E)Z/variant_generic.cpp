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
#if defined(ARDUINO_GENERIC_G553VBZX) || defined(ARDUINO_GENERIC_G553VCZX) ||\
    defined(ARDUINO_GENERIC_G553VEZX) || defined(ARDUINO_GENERIC_G554VEZX) ||\
    defined(ARDUINO_GENERIC_G563VEZX) || defined(ARDUINO_GENERIC_G564VBZX) ||\
    defined(ARDUINO_GENERIC_G564VCZX) || defined(ARDUINO_GENERIC_G564VEZX)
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
  PC_10,  // D41
  PC_11,  // D42
  PC_12,  // D43
  PC_13,  // D44
  PC_14,  // D45
  PC_15,  // D46
  PD_2,   // D47
  PD_3,   // D48
  PD_4,   // D49
  PD_5,   // D50
  PD_6,   // D51
  PD_7,   // D52
  PD_8,   // D53/A23
  PD_9,   // D54/A24
  PD_10,  // D55/A25
  PD_11,  // D56/A26
  PD_12,  // D57/A27
  PD_13,  // D58/A28
  PD_14,  // D59/A29
  PD_15,  // D60
  PE_2,   // D61
  PE_3,   // D62
  PE_4,   // D63
  PE_5,   // D64
  PE_6,   // D65
  PE_7,   // D66
  PE_8,   // D67
  PE_11,  // D68
  PE_12,  // D69/A30
  PE_13,  // D70/A31
  PE_14,  // D71/A32
  PE_15,  // D72/A33
  PF_2,   // D73
  PF_4,   // D74
  PF_7,   // D75
  PF_9,   // D76
  PF_10,  // D77
  PF_15,  // D78/A34
  PG_2,   // D79
  PG_3,   // D80
  PG_4,   // D81
  PG_10,  // D82
  PG_11,  // D83
  PH_0,   // D84/A35
  PH_1    // D85/A36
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
  53, // A23, PD8
  54, // A24, PD9
  55, // A25, PD10
  56, // A26, PD11
  57, // A27, PD12
  58, // A28, PD13
  59, // A29, PD14
  69, // A30, PE12
  70, // A31, PE13
  71, // A32, PE14
  72, // A33, PE15
  78, // A34, PF15
  84, // A35, PH0
  85  // A36, PH1
};

#endif /* ARDUINO_GENERIC_* */
