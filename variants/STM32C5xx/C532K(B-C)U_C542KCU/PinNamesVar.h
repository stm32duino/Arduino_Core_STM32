/* Alternate pin name */
PA_1_ALT1  = PA_1  | ALT1,
PA_2_ALT1  = PA_2  | ALT1,
PA_3_ALT1  = PA_3  | ALT1,
PA_4_ALT1  = PA_4  | ALT1,
PA_5_ALT1  = PA_5  | ALT1,
PA_5_ALT2  = PA_5  | ALT2,
PA_7_ALT1  = PA_7  | ALT1,
PA_7_ALT2  = PA_7  | ALT2,
PA_8_ALT1  = PA_8  | ALT1,
PA_8_ALT2  = PA_8  | ALT2,
PA_9_ALT1  = PA_9  | ALT1,
PA_9_ALT2  = PA_9  | ALT2,
PA_11_ALT1 = PA_11 | ALT1,
PA_12_ALT1 = PA_12 | ALT1,
PA_15_ALT1 = PA_15 | ALT1,
PA_15_ALT2 = PA_15 | ALT2,
PB_0_ALT1  = PB_0  | ALT1,
PB_1_ALT1  = PB_1  | ALT1,
PB_3_ALT1  = PB_3  | ALT1,
PB_4_ALT1  = PB_4  | ALT1,
PB_6_ALT1  = PB_6  | ALT1,
PB_6_ALT2  = PB_6  | ALT2,
PB_7_ALT1  = PB_7  | ALT1,
PB_15_ALT1 = PB_15 | ALT1,
PB_15_ALT2 = PB_15 | ALT2,

/* SYS_WKUP */
#ifdef HAL_PWR_WAKEUP_PIN_1
  SYS_WKUP1 = PA_0,
#endif
#ifdef HAL_PWR_WAKEUP_PIN_2
  SYS_WKUP2 = PA_2,
#endif
#ifdef HAL_PWR_WAKEUP_PIN_3
  SYS_WKUP3 = NC,
#endif
#ifdef HAL_PWR_WAKEUP_PIN_4
  SYS_WKUP4 = NC,
#endif
#ifdef HAL_PWR_WAKEUP_PIN_5
  SYS_WKUP5 = PB_7,
#endif
#ifdef HAL_PWR_WAKEUP_PIN_6
  SYS_WKUP6 = NC,
#endif
#ifdef HAL_PWR_WAKEUP_PIN_7
  SYS_WKUP7 = NC,
#endif
#ifdef HAL_PWR_WAKEUP_PIN_8
  SYS_WKUP8 = NC,
#endif

/* USB */
#ifdef USBCON
  USB_DM  = PA_11,
  USB_DP  = PA_12,
  USB_SOF = PA_8,
#endif
