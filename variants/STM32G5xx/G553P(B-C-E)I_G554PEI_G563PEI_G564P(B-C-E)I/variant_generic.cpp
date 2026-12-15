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
#if defined(ARDUINO_GENERIC_G553PBIX) || defined(ARDUINO_GENERIC_G553PCIX) ||\
    defined(ARDUINO_GENERIC_G553PEIX) || defined(ARDUINO_GENERIC_G554PEIX) ||\
    defined(ARDUINO_GENERIC_G563PEIX) || defined(ARDUINO_GENERIC_G564PBIX) ||\
    defined(ARDUINO_GENERIC_G564PCIX) || defined(ARDUINO_GENERIC_G564PEIX)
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
  PD_0,   // D47
  PD_1,   // D48
  PD_2,   // D49
  PD_3,   // D50
  PD_4,   // D51
  PD_5,   // D52
  PD_6,   // D53
  PD_7,   // D54
  PD_8,   // D55/A23
  PD_9,   // D56/A24
  PD_10,  // D57/A25
  PD_11,  // D58/A26
  PD_12,  // D59/A27
  PD_13,  // D60/A28
  PD_14,  // D61/A29
  PD_15,  // D62
  PE_2,   // D63
  PE_3,   // D64
  PE_4,   // D65
  PE_5,   // D66
  PE_6,   // D67
  PE_7,   // D68
  PE_8,   // D69
  PE_9,   // D70
  PE_10,  // D71/A30
  PE_11,  // D72
  PE_12,  // D73/A31
  PE_13,  // D74/A32
  PE_14,  // D75/A33
  PE_15,  // D76/A34
  PF_0,   // D77
  PF_2,   // D78
  PF_3,   // D79
  PF_4,   // D80
  PF_7,   // D81
  PF_8,   // D82
  PF_9,   // D83
  PF_10,  // D84
  PF_15,  // D85/A35
  PG_2,   // D86
  PG_3,   // D87
  PG_4,   // D88
  PG_5,   // D89
  PG_9,   // D90
  PG_10,  // D91
  PG_11,  // D92
  PG_12,  // D93
  PG_13,  // D94
  PG_14,  // D95
  PH_0,   // D96/A36
  PH_1,   // D97/A37
  PH_5    // D98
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
  55, // A23, PD8
  56, // A24, PD9
  57, // A25, PD10
  58, // A26, PD11
  59, // A27, PD12
  60, // A28, PD13
  61, // A29, PD14
  71, // A30, PE10
  73, // A31, PE12
  74, // A32, PE13
  75, // A33, PE14
  76, // A34, PE15
  85, // A35, PF15
  96, // A36, PH0
  97  // A37, PH1
};

#endif /* ARDUINO_GENERIC_* */
