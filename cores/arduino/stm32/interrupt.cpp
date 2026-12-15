/**
  ******************************************************************************
  * @file    interrupt.cpp
  * @author  WI6LABS
  * @version V1.0.0
  * @date    01-August-2016
  * @brief   provide an interface to enable/disable interruptions
  *
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2016 STMicroelectronics</center></h2>
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */
#include "interrupt.h"
#include "lock_resource.h"
#include "stm32yyxx_ll_exti.h"
#include "stm32yyxx_ll_gpio.h"

#if !defined(HAL_EXTI_MODULE_DISABLED)

/* Private Types */
#if defined(STM32WB0x) || defined(STM32WL3x)
static std::function<void(void)> gpio_callback[2][16] = {
  {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
  }
};
#else
/*As we can have only one interrupt/pin id, don't need to get the port info*/
typedef struct {
  IRQn_Type irqnb;
  std::function<void(void)> callback;
#if defined(STM32C5xx) || defined(STM32G5xx)
  hal_exti_handle_t hexti;
#endif
} gpio_irq_conf_str;

/* Private_Defines */
#define NB_EXTI   (16)

/* Private Variables */
static gpio_irq_conf_str gpio_irq_conf[NB_EXTI] = {
#if defined (STM32C0xx) || defined (STM32F0xx) || defined (STM32G0xx) ||\
    defined (STM32L0xx) || defined (STM32U0xx)
  {.irqnb = EXTI0_1_IRQn,   .callback = NULL}, //GPIO_PIN_0
  {.irqnb = EXTI0_1_IRQn,   .callback = NULL}, //GPIO_PIN_1
  {.irqnb = EXTI2_3_IRQn,   .callback = NULL}, //GPIO_PIN_2
  {.irqnb = EXTI2_3_IRQn,   .callback = NULL}, //GPIO_PIN_3
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_4
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_5
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_6
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_7
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_8
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_9
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_10
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_11
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_12
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_13
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}, //GPIO_PIN_14
  {.irqnb = EXTI4_15_IRQn,  .callback = NULL}  //GPIO_PIN_15
#elif defined(STM32C5xx) || defined(STM32G5xx)
  {
    .irqnb = EXTI0_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_0, .ll_line = LL_EXTI_LINE_0,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_0
  {
    .irqnb = EXTI1_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_1, .ll_line = LL_EXTI_LINE_1,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_1
  {
    .irqnb = EXTI2_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_2, .ll_line = LL_EXTI_LINE_2,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_2
  {
    .irqnb = EXTI3_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_3, .ll_line = LL_EXTI_LINE_3,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_3
  {
    .irqnb = EXTI4_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_4, .ll_line = LL_EXTI_LINE_4,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_4
  {
    .irqnb = EXTI5_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_5, .ll_line = LL_EXTI_LINE_5,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_5
  {
    .irqnb = EXTI6_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_6, .ll_line = LL_EXTI_LINE_6,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_6
  {
    .irqnb = EXTI7_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_7, .ll_line = LL_EXTI_LINE_7,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_7
  {
    .irqnb = EXTI8_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_8, .ll_line = LL_EXTI_LINE_8,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_8
  {
    .irqnb = EXTI9_IRQn,     .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_9, .ll_line = LL_EXTI_LINE_9,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_9
  {
    .irqnb = EXTI10_IRQn,    .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_10, .ll_line = LL_EXTI_LINE_10,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_10
  {
    .irqnb = EXTI11_IRQn,    .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_11, .ll_line = LL_EXTI_LINE_11,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_11
  {
    .irqnb = EXTI12_IRQn,    .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_12, .ll_line = LL_EXTI_LINE_12,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_12
  {
    .irqnb = EXTI13_IRQn,    .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_13, .ll_line = LL_EXTI_LINE_13,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_13
  {
    .irqnb = EXTI14_IRQn,    .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_14, .ll_line = LL_EXTI_LINE_14,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  }, //GPIO_PIN_14
  {
    .irqnb = EXTI15_IRQn,    .callback = NULL,
    .hexti = {
      .line = HAL_EXTI_LINE_15, .ll_line = LL_EXTI_LINE_15,
      .global_state = HAL_EXTI_STATE_RESET, .prev_state = HAL_EXTI_STATE_RESET
    }
  } //GPIO_PIN_15
#elif defined (STM32H5xx) || defined (STM32MP1xx) || defined (STM32L5xx) ||\
      defined (STM32U3xx) || defined (STM32U5xx) || defined (STM32WBAxx)
  {.irqnb = EXTI0_IRQn,     .callback = NULL}, //GPIO_PIN_0
  {.irqnb = EXTI1_IRQn,     .callback = NULL}, //GPIO_PIN_1
  {.irqnb = EXTI2_IRQn,     .callback = NULL}, //GPIO_PIN_2
  {.irqnb = EXTI3_IRQn,     .callback = NULL}, //GPIO_PIN_3
  {.irqnb = EXTI4_IRQn,     .callback = NULL}, //GPIO_PIN_4
  {.irqnb = EXTI5_IRQn,     .callback = NULL}, //GPIO_PIN_5
  {.irqnb = EXTI6_IRQn,     .callback = NULL}, //GPIO_PIN_6
  {.irqnb = EXTI7_IRQn,     .callback = NULL}, //GPIO_PIN_7
  {.irqnb = EXTI8_IRQn,     .callback = NULL}, //GPIO_PIN_8
  {.irqnb = EXTI9_IRQn,     .callback = NULL}, //GPIO_PIN_9
  {.irqnb = EXTI10_IRQn,    .callback = NULL}, //GPIO_PIN_10
  {.irqnb = EXTI11_IRQn,    .callback = NULL}, //GPIO_PIN_11
  {.irqnb = EXTI12_IRQn,    .callback = NULL}, //GPIO_PIN_12
  {.irqnb = EXTI13_IRQn,    .callback = NULL}, //GPIO_PIN_13
  {.irqnb = EXTI14_IRQn,    .callback = NULL}, //GPIO_PIN_14
  {.irqnb = EXTI15_IRQn,    .callback = NULL}  //GPIO_PIN_15
#else
  {.irqnb = EXTI0_IRQn,     .callback = NULL}, //GPIO_PIN_0
  {.irqnb = EXTI1_IRQn,     .callback = NULL}, //GPIO_PIN_1
  {.irqnb = EXTI2_IRQn,     .callback = NULL}, //GPIO_PIN_2
  {.irqnb = EXTI3_IRQn,     .callback = NULL}, //GPIO_PIN_3
  {.irqnb = EXTI4_IRQn,     .callback = NULL}, //GPIO_PIN_4
  {.irqnb = EXTI9_5_IRQn,   .callback = NULL}, //GPIO_PIN_5
  {.irqnb = EXTI9_5_IRQn,   .callback = NULL}, //GPIO_PIN_6
  {.irqnb = EXTI9_5_IRQn,   .callback = NULL}, //GPIO_PIN_7
  {.irqnb = EXTI9_5_IRQn,   .callback = NULL}, //GPIO_PIN_8
  {.irqnb = EXTI9_5_IRQn,   .callback = NULL}, //GPIO_PIN_9
  {.irqnb = EXTI15_10_IRQn, .callback = NULL}, //GPIO_PIN_10
  {.irqnb = EXTI15_10_IRQn, .callback = NULL}, //GPIO_PIN_11
  {.irqnb = EXTI15_10_IRQn, .callback = NULL}, //GPIO_PIN_12
  {.irqnb = EXTI15_10_IRQn, .callback = NULL}, //GPIO_PIN_13
  {.irqnb = EXTI15_10_IRQn, .callback = NULL}, //GPIO_PIN_14
  {.irqnb = EXTI15_10_IRQn, .callback = NULL}  //GPIO_PIN_15
#endif
};

static const uint32_t ll_exti_lines[NB_EXTI] = {
  LL_EXTI_LINE_0,  LL_EXTI_LINE_1,  LL_EXTI_LINE_2,  LL_EXTI_LINE_3,
  LL_EXTI_LINE_4,  LL_EXTI_LINE_5,  LL_EXTI_LINE_6,  LL_EXTI_LINE_7,
  LL_EXTI_LINE_8,  LL_EXTI_LINE_9,  LL_EXTI_LINE_10, LL_EXTI_LINE_11,
  LL_EXTI_LINE_12, LL_EXTI_LINE_13, LL_EXTI_LINE_14, LL_EXTI_LINE_15
};
#endif /* STM32WB0x || STM32WL3x */

/* Private Functions */
/**
  * @brief Return the ID of a GPIO pin, i.e. its bit index in the port.
  * @param pin One of the GPIO pins.
  * @return The bit index of the pin.
  */
static uint8_t get_pin_id(uint16_t pin)
{
  uint8_t id = 0;

  while (pin != 0x0001) {
    pin = pin >> 1;
    id++;
  }

  return id;
}

void stm32_interrupt_enable(PinName pn, callback_function_t callback, uint32_t mode)
{
  uint16_t pin = STM_GPIO_PIN(pn);
  uint8_t id = get_pin_id(pin);

#if defined(USE_HALV2_DRIVER)
  hal_exti_handle_t *hexti = &gpio_irq_conf[id].hexti;
  hal_exti_config_t config = {};
  HAL_EXTI_Init(hexti, hexti->line);
  config.trigger = (hal_exti_trigger_t)mode;
  config.gpio_port = (hal_exti_gpio_port_t)STM_PORT(pn);
  HAL_EXTI_SetConfig(hexti, &config);
  HAL_EXTI_Enable(hexti, HAL_EXTI_MODE_INTERRUPT);
#else
  GPIO_InitTypeDef GPIO_InitStruct;
  GPIO_TypeDef *port = set_GPIO_Port_Clock(STM_PORT(pn));
  if (port) {
    // GPIO pin configuration
    GPIO_InitStruct.Pin       = pin;
    GPIO_InitStruct.Mode      = mode;
    GPIO_InitStruct.Pull      = LL_GPIO_GetPinPull(port, STM_LL_GPIO_PIN(pn));
    GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
    hsem_lock(CFG_HW_GPIO_SEMID, HSEM_LOCK_DEFAULT_RETRY);
    HAL_GPIO_Init(port, &GPIO_InitStruct);
    hsem_unlock(CFG_HW_GPIO_SEMID);
  }
#endif
  IRQn_Type irqnb;
#if defined(STM32WB0x) || defined(STM32WL3x)
  if (port == GPIOA) {
    irqnb = GPIOA_IRQn;
    gpio_callback[0][id] = callback;
  } else {
    irqnb = GPIOB_IRQn;
    gpio_callback[1][id] = callback;
  }
#else
  gpio_irq_conf[id].callback = callback;
  irqnb = gpio_irq_conf[id].irqnb;
#endif /* STM32WB0x || */
  // Enable and set EXTI Interrupt
#if defined(USE_HALV2_DRIVER)
  HAL_CORTEX_NVIC_SetPriority(irqnb, (hal_cortex_nvic_preemp_priority_t)EXTI_IRQ_PRIO, (hal_cortex_nvic_sub_priority_t)EXTI_IRQ_SUBPRIO);
  HAL_CORTEX_NVIC_EnableIRQ(irqnb);
#else
  HAL_NVIC_SetPriority(irqnb, EXTI_IRQ_PRIO, EXTI_IRQ_SUBPRIO);
  HAL_NVIC_EnableIRQ(irqnb);
#endif
}

void stm32_interrupt_disable(GPIO_TypeDef *port, uint16_t pin)
{
  (void)port;
  uint8_t id = get_pin_id(pin);
#if defined(STM32WB0x) || defined(STM32WL3x)
  uint8_t pid = 0;
  IRQn_Type irqnb;
  if (port == GPIOA) {
    irqnb = GPIOA_IRQn;
    gpio_callback[0][id] = NULL;
  } else {
    irqnb = GPIOB_IRQn;
    gpio_callback[1][id] = NULL;
    pid = 1;
  }
  /* Check if irq always required */
  for (int i = 0; i < 16; i++) {
    if (gpio_callback[pid][i] != NULL) {
      return;
    }
  }
  HAL_NVIC_DisableIRQ(irqnb);
#else
#if defined(STM32C5xx) || defined(STM32G5xx)
  HAL_EXTI_DeInit(&gpio_irq_conf[id].hexti);
#endif
  LL_EXTI_DisableIT_0_31(ll_exti_lines[id]);
#if defined(USE_HALV2_DRIVER)
  HAL_CORTEX_NVIC_DisableIRQ(gpio_irq_conf[id].irqnb);
#else
  HAL_NVIC_DisableIRQ(gpio_irq_conf[id].irqnb);
#endif
  gpio_irq_conf[id].callback = NULL;
  for (int i = 0; i < NB_EXTI; i++) {
    if (gpio_irq_conf[id].irqnb == gpio_irq_conf[i].irqnb
        && gpio_irq_conf[i].callback != NULL) {
      return;
    }
  }
#endif /* STM32WB0x || STM32WL3x */
}

#ifdef __cplusplus
extern "C" {
#endif
#if defined(STM32WB0x) || defined(STM32WL3x)
/**
  * @brief Callback called by the HAL when a valid GPIO interrupt is detected.
  * @param GPIOx GPIO port that triggered the interrupt.
  * @param GPIO_Pin GPIO pin that triggered the interrupt.
  */
void HAL_GPIO_EXTI_Callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
  uint8_t id = get_pin_id(GPIO_Pin);
  uint8_t pid = (GPIOx == GPIOA) ? 0 : 1;

  if (gpio_callback[pid][id] != NULL) {
    gpio_callback[pid][id]();
  }
}

/**
  * @brief This function handles the GPIOA interrupt request.
  */
void GPIOA_IRQHandler(void)
{
  uint32_t line = SYSCFG_IO_DTR_PA0_DT;
  for (uint16_t GPIO_Pin = 0; GPIO_Pin < 16; GPIO_Pin++, line <<= 1) {
    if (LL_EXTI_IsActiveFlag(line) != 0) {
      HAL_GPIO_EXTI_IRQHandler(GPIOA, 1 << GPIO_Pin);
    }
  }
}

/**
  * @brief This function handles the GPIOB interrupt request.
  */
void GPIOB_IRQHandler(void)
{
  uint32_t line = SYSCFG_IO_DTR_PB0_DT;
  for (uint16_t GPIO_Pin = 0; GPIO_Pin < 16; GPIO_Pin++, line <<= 1) {
    if (LL_EXTI_IsActiveFlag(line) != 0) {
      HAL_GPIO_EXTI_IRQHandler(GPIOB, 1 << GPIO_Pin);
    }
  }
}
#else
#if defined(STM32C5xx) || defined(STM32G5xx)
/**
  * @brief Callback called by the HAL when a valid EXTI interrupt is detected.
  * @param hexti EXTI handle that triggered the interrupt.
  * @param trigger Trigger that fired the interrupt (unused).
  */
void HAL_EXTI_TriggerCallback(hal_exti_handle_t *hexti, hal_exti_trigger_t trigger)
{
  (void)trigger;
  for (uint8_t i = 0; i < NB_EXTI; i++) {
    if ((hexti == &gpio_irq_conf[i].hexti) && (gpio_irq_conf[i].callback != NULL)) {
      gpio_irq_conf[i].callback();
      break;
    }
  }
}
#else
/**
  * @brief Callback called by the HAL when a valid EXTI interrupt is detected.
  * @param GPIO_Pin GPIO pin that triggered the interrupt.
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  uint8_t irq_id = get_pin_id(GPIO_Pin);

  if (gpio_irq_conf[irq_id].callback != NULL) {
    gpio_irq_conf[irq_id].callback();
  }
}
#endif /* STM32C5xx || STM32G5xx */
#if defined(STM32C0xx) || defined(STM32G0xx) || defined(STM32H5xx) || \
    defined(STM32MP1xx) || defined(STM32L5xx) || defined(STM32U0xx) || \
    defined(STM32U3xx)  || defined(STM32U5xx)  || defined(STM32WBAxx)
/**
  * @brief EXTI line detection callback.
  * @param GPIO_Pin Specifies the port pin connected to corresponding EXTI line.
  */
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
  HAL_GPIO_EXTI_Callback(GPIO_Pin);
}

/**
  * @brief EXTI line detection callback.
  * @param GPIO_Pin Specifies the port pin connected to corresponding EXTI line.
  */
void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
  HAL_GPIO_EXTI_Callback(GPIO_Pin);
}
#endif

#if defined(STM32C0xx) || defined(STM32F0xx) || defined(STM32G0xx) || \
    defined(STM32L0xx) || defined(STM32U0xx)
/**
  * @brief This function handles external line 0 to 1 interrupt request.
  */
void EXTI0_1_IRQHandler(void)
{
  uint32_t pin;
  for (pin = GPIO_PIN_0; pin <= GPIO_PIN_1; pin = pin << 1) {
    HAL_GPIO_EXTI_IRQHandler(pin);
  }
}


/**
  * @brief This function handles external line 2 to 3 interrupt request.
  */
void EXTI2_3_IRQHandler(void)
{
  uint32_t pin;
  for (pin = GPIO_PIN_2; pin <= GPIO_PIN_3; pin = pin << 1) {
    HAL_GPIO_EXTI_IRQHandler(pin);
  }
}

/**
  * @brief This function handles external line 4 to 15 interrupt request.
  */
void EXTI4_15_IRQHandler(void)
{
  uint32_t pin;
  for (pin = GPIO_PIN_4; pin <= GPIO_PIN_15; pin = pin << 1) {
    HAL_GPIO_EXTI_IRQHandler(pin);
  }
}
#elif defined(STM32C5xx) || defined(STM32G5xx)
/**
  * @brief This function handles external line 0 interrupt request.
  */
void EXTI0_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[0].hexti);
}
/**
  * @brief This function handles external line 1 interrupt request.
  */
void EXTI1_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[1].hexti);
}
/**
  * @brief This function handles external line 2 interrupt request.
  */
void EXTI2_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[2].hexti);
}
/**
  * @brief This function handles external line 3 interrupt request.
  */
void EXTI3_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[3].hexti);
}
/**
  * @brief This function handles external line 4 interrupt request.
  */
void EXTI4_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[4].hexti);
}
/**
  * @brief This function handles external line 5 interrupt request.
  */
void EXTI5_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[5].hexti);
}
/**
  * @brief This function handles external line 6 interrupt request.
  */
void EXTI6_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[6].hexti);
}
/**
  * @brief This function handles external line 7 interrupt request.
  */
void EXTI7_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[7].hexti);
}
/**
  * @brief This function handles external line 8 interrupt request.
  */
void EXTI8_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[8].hexti);
}
/**
  * @brief This function handles external line 9 interrupt request.
  */
void EXTI9_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[9].hexti);
}
/**
  * @brief This function handles external line 10 interrupt request.
  */
void EXTI10_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[10].hexti);
}
/**
  * @brief This function handles external line 11 interrupt request.
  */
void EXTI11_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[11].hexti);
}
/**
  * @brief This function handles external line 12 interrupt request.
  */
void EXTI12_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[12].hexti);
}
/**
  * @brief This function handles external line 13 interrupt request.
  */
void EXTI13_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[13].hexti);
}
/**
  * @brief This function handles external line 14 interrupt request.
  */
void EXTI14_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[14].hexti);
}
/**
  * @brief This function handles external line 15 interrupt request.
  */
void EXTI15_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&gpio_irq_conf[15].hexti);
}
#else
/**
  * @brief This function handles external line 0 interrupt request.
  */
void EXTI0_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

/**
  * @brief This function handles external line 1 interrupt request.
  */
void EXTI1_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
}

/**
  * @brief This function handles external line 2 interrupt request.
  */
void EXTI2_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_2);
}

/**
  * @brief This function handles external line 3 interrupt request.
  */
void EXTI3_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_3);
}

/**
  * @brief This function handles external line 4 interrupt request.
  */
void EXTI4_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_4);
}

#if !defined(STM32H5xx) && !defined(STM32MP1xx) && !defined(STM32L5xx) && \
    !defined(STM32U3xx) && !defined(STM32U5xx) &&  !defined(STM32WBAxx)
/**
  * @brief This function handles external line 5 to 9 interrupt request.
  */
void EXTI9_5_IRQHandler(void)
{
  uint32_t pin;
  for (pin = GPIO_PIN_5; pin <= GPIO_PIN_9; pin = pin << 1) {
    HAL_GPIO_EXTI_IRQHandler(pin);
  }
}

/**
  * @brief This function handles external line 10 to 15 interrupt request.
  */
void EXTI15_10_IRQHandler(void)
{
  uint32_t pin;
  for (pin = GPIO_PIN_10; pin <= GPIO_PIN_15; pin = pin << 1) {
    HAL_GPIO_EXTI_IRQHandler(pin);
  }
}
#else /* STM32H5xx || STM32MP1xx || STM32L5xx || STM32U3xx || STM32U5xx || STM32WBAxx */

/**
  * @brief This function handles external line 5 interrupt request.
  */
void EXTI5_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_5);
}

/**
  * @brief This function handles external line 6 interrupt request.
  */
void EXTI6_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_6);
}

/**
  * @brief This function handles external line 7 interrupt request.
  */
void EXTI7_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
}

/**
  * @brief This function handles external line 8 interrupt request.
  */
void EXTI8_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_8);
}

/**
  * @brief This function handles external line 9 interrupt request.
  */
void EXTI9_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_9);
}

/**
  * @brief This function handles external line 10 interrupt request.
  */
void EXTI10_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_10);
}

/**
  * @brief This function handles external line 11 interrupt request.
  */
void EXTI11_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_11);
}

/**
  * @brief This function handles external line 12 interrupt request.
  */
void EXTI12_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_12);
}

/**
  * @brief This function handles external line 13 interrupt request.
  */
void EXTI13_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13);
}

/**
  * @brief This function handles external line 14 interrupt request.
  */
void EXTI14_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_14);
}

/**
  * @brief This function handles external line 15 interrupt request.
  */
void EXTI15_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_15);
}
#endif
#endif
#endif /* STM32WB0x || STM32WL3x */
#ifdef __cplusplus
}
#endif
#endif /* !HAL_EXTI_MODULE_DISABLED */
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
