/*
  HardwareSerial.cpp - Hardware serial library for Wiring
  Copyright (c) 2006 Nicholas Zambetti.  All right reserved.

  This library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Lesser General Public
  License as published by the Free Software Foundation; either
  version 2.1 of the License, or (at your option) any later version.

  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  Lesser General Public License for more details.

  You should have received a copy of the GNU Lesser General Public
  License along with this library; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA

  Modified 23 November 2006 by David A. Mellis
  Modified 28 September 2010 by Mark Sproul
  Modified 14 August 2012 by Alarus
  Modified 3 December 2013 by Matthijs Kooijman
*/

/**
 * @file Serial.cpp
 * @brief Hardware serial (Uart class) implementation and SerialN / SerialLPN instances.
 */

#include <stdio.h>
#include "Arduino.h"
#include "Serial.h"

#if defined(HAL_UART_MODULE_ENABLED) && !defined(HAL_UART_MODULE_ONLY)
#if defined(HAVE_HWSERIAL1) || defined(HAVE_HWSERIAL2) || defined(HAVE_HWSERIAL3) ||\
  defined(HAVE_HWSERIAL4) || defined(HAVE_HWSERIAL5) || defined(HAVE_HWSERIAL6) ||\
  defined(HAVE_HWSERIAL7) || defined(HAVE_HWSERIAL8) || defined(HAVE_HWSERIAL9) ||\
  defined(HAVE_HWSERIAL10) || defined(HAVE_HWSERIALLP1) || defined(HAVE_HWSERIALLP2) ||\
  defined(HAVE_HWSERIALLP3)
  // SerialEvent functions are weak, so when the user doesn't define them,
  // the linker just sets their address to 0 (which is checked below).
  #if defined(HAVE_HWSERIAL1)
    Uart Serial1(USART1);
    void serialEvent1() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL2)
    Uart Serial2(USART2);
    void serialEvent2() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL3)
    Uart Serial3(USART3);
    void serialEvent3() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL4)
    #if defined(USART4)
      Uart Serial4(USART4);
    #else
      Uart Serial4(UART4);
    #endif
    void serialEvent4() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL5)
    #if defined(USART5)
      Uart Serial5(USART5);
    #else
      Uart Serial5(UART5);
    #endif
    void serialEvent5() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL6)
    Uart Serial6(USART6);
    void serialEvent6() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL7)
    #if defined(USART7)
      Uart Serial7(USART7);
    #else
      Uart Serial7(UART7);
    #endif
    void serialEvent7() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL8)
    #if defined(USART8)
      Uart Serial8(USART8);
    #else
      Uart Serial8(UART8);
    #endif
    void serialEvent8() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL9)
    Uart Serial9(UART9);
    void serialEvent9() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIAL10)
    #if defined(USART10)
      Uart Serial10(USART10);
    #else
      Uart Serial10(UART10);
    #endif
    void serialEvent10() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIALLP1)
    Uart SerialLP1(LPUART1);
    void serialEventLP1() __attribute__((weak));
  #endif

  #if defined(HAVE_HWSERIALLP2)
    Uart SerialLP2(LPUART2);
    void serialEventLP2() __attribute__((weak));
  #endif
  #if defined(HAVE_HWSERIALLP3)
    Uart SerialLP3(LPUART3);
    void serialEventLP3() __attribute__((weak));
  #endif
#endif // HAVE_HWSERIALx

// Constructors ////////////////////////////////////////////////////////////////
Uart::Uart(pin_size_t _rx, pin_size_t _tx, pin_size_t _rts, pin_size_t _cts)
{
  init(digitalPinToPinName(_rx), digitalPinToPinName(_tx), digitalPinToPinName(_rts), digitalPinToPinName(_cts));
}

Uart::Uart(PinName _rx, PinName _tx, PinName _rts, PinName _cts)
{
  init(_rx, _tx, _rts, _cts);
}

Uart::Uart(void *peripheral, HalfDuplexMode_t halfDuplex)
{
  // If PIN_SERIALy_RX is not defined assume half-duplex
  _serial.pin_rx = NC;
  // If Serial is defined in variant set
  // the Rx/Tx pins for com port if defined
#if defined(Serial) && defined(PIN_SERIAL_TX)
#if !defined(USBCON) || defined(USBD_USE_CDC) && defined(DISABLE_GENERIC_SERIALUSB)
  if ((void *)this == (void *)&Serial) {
#if defined(PIN_SERIAL_RX)
    setRx(PIN_SERIAL_RX);
#endif
    setTx(PIN_SERIAL_TX);
  } else
#endif
#endif
#if defined(PIN_SERIAL1_TX) && defined(USART1_BASE)
    if (peripheral == USART1) {
#if defined(PIN_SERIAL1_RX)
      setRx(PIN_SERIAL1_RX);
#endif
      setTx(PIN_SERIAL1_TX);
    } else
#endif
#if defined(PIN_SERIAL2_TX) && defined(USART2_BASE)
      if (peripheral == USART2) {
#if defined(PIN_SERIAL2_RX)
        setRx(PIN_SERIAL2_RX);
#endif
        setTx(PIN_SERIAL2_TX);
      } else
#endif
#if defined(PIN_SERIAL3_TX) && defined(USART3_BASE)
        if (peripheral == USART3) {
#if defined(PIN_SERIAL3_RX)
          setRx(PIN_SERIAL3_RX);
#endif
          setTx(PIN_SERIAL3_TX);
        } else
#endif
#if defined(PIN_SERIAL4_TX) &&\
   (defined(USART4_BASE) || defined(UART4_BASE))
#if defined(USART4_BASE)
          if (peripheral == USART4)
#elif defined(UART4_BASE)
          if (peripheral == UART4)
#endif
          {
#if defined(PIN_SERIAL4_RX)
            setRx(PIN_SERIAL4_RX);
#endif
            setTx(PIN_SERIAL4_TX);
          } else
#endif
#if defined(PIN_SERIAL5_TX) &&\
   (defined(USART5_BASE) || defined(UART5_BASE))
#if defined(USART5_BASE)
            if (peripheral == USART5)
#elif defined(UART5_BASE)
            if (peripheral == UART5)
#endif
            {
#if defined(PIN_SERIAL5_RX)
              setRx(PIN_SERIAL5_RX);
#endif
              setTx(PIN_SERIAL5_TX);
            } else
#endif
#if defined(PIN_SERIAL6_TX) && defined(USART6_BASE)
              if (peripheral == USART6) {
#if defined(PIN_SERIAL6_RX)
                setRx(PIN_SERIAL6_RX);
#endif
                setTx(PIN_SERIAL6_TX);
              } else
#endif
#if defined(PIN_SERIAL7_TX) &&\
   (defined(USART7_BASE) || defined(UART7_BASE))
#if defined(USART7_BASE)
                if (peripheral == USART7)
#elif defined(UART7_BASE)
                if (peripheral == UART7)
#endif
                {
#if defined(PIN_SERIAL7_RX)
                  setRx(PIN_SERIAL7_RX);
#endif
                  setTx(PIN_SERIAL7_TX);
                } else
#endif
#if defined(PIN_SERIAL8_TX) &&\
   (defined(USART8_BASE) || defined(UART8_BASE))
#if defined(USART8_BASE)
                  if (peripheral == USART8)
#elif defined(UART8_BASE)
                  if (peripheral == UART8)
#endif
                  {
#if defined(PIN_SERIAL8_RX)
                    setRx(PIN_SERIAL8_RX);
#endif
                    setTx(PIN_SERIAL8_TX);
                  } else
#endif
#if defined(PIN_SERIAL9_TX) && defined(UART9_BASE)
                    if (peripheral == UART9) {
#if defined(PIN_SERIAL9_RX)
                      setRx(PIN_SERIAL9_RX);
#endif
                      setTx(PIN_SERIAL9_TX);
                    } else
#endif
#if defined(PIN_SERIAL10_TX) &&\
   (defined(USART10_BASE) || defined(UART10_BASE))
#if defined(USART10_BASE)
                      if (peripheral == USART10)
#elif defined(UART10_BASE)
                      if (peripheral == UART10)
#endif
                      {
#if defined(PIN_SERIAL10_RX)
                        setRx(PIN_SERIAL10_RX);
#endif
                        setTx(PIN_SERIAL10_TX);
                      } else
#endif
#if defined(PIN_SERIALLP1_TX) && defined(LPUART1_BASE)
                        if (peripheral == LPUART1) {
#if defined(PIN_SERIALLP1_RX)
                          setRx(PIN_SERIALLP1_RX);
#endif
                          setTx(PIN_SERIALLP1_TX);
                        } else
#endif
#if defined(PIN_SERIALLP2_TX) && defined(LPUART2_BASE)
                          if (peripheral == LPUART2) {
#if defined(PIN_SERIALLP2_RX)
                            setRx(PIN_SERIALLP2_RX);
#endif
                            setTx(PIN_SERIALLP2_TX);
                          } else
#endif
#if defined(PIN_SERIALLP3_TX) && defined(LPUART3_BASE)
                            if (peripheral == LPUART3) {
#if defined(PIN_SERIALLP3_RX)
                              setRx(PIN_SERIALLP3_RX);
#endif
                              setTx(PIN_SERIALLP3_TX);
                            } else
#endif
#if defined(PIN_SERIAL_TX)
                              // If PIN_SERIAL_TX is defined but Serial is mapped on other peripheral
                              // (usually SerialUSB) use the pins defined for specified peripheral
                              // instead of the first one found
                              if ((pinmap_peripheral(digitalPinToPinName(PIN_SERIAL_TX), PinMap_UART_TX) == peripheral)) {
#if defined(PIN_SERIAL_RX)
                                setRx(PIN_SERIAL_RX);
#endif
                                setTx(PIN_SERIAL_TX);
                              } else
#endif
                              {
                                // else get the pins of the first peripheral occurrence in PinMap
                                _serial.pin_rx = pinmap_pin(peripheral, PinMap_UART_RX);
                                _serial.pin_tx = pinmap_pin(peripheral, PinMap_UART_TX);
                              }
  if (halfDuplex == HALF_DUPLEX_ENABLED) {
    _serial.pin_rx = NC;
  }
  init(_serial.pin_rx, _serial.pin_tx);
}

Uart::Uart(pin_size_t _rxtx)
{
  init(NC, digitalPinToPinName(_rxtx));
}

Uart::Uart(PinName _rxtx)
{
  init(NC, _rxtx);
}

void Uart::init(PinName _rx, PinName _tx, PinName _rts, PinName _cts)
{
  if (_rx == _tx) {
    _serial.pin_rx = NC;
  } else {
    _serial.pin_rx = _rx;
  }
  _serial.pin_tx = _tx;
  _serial.pin_rts = _rts;
  _serial.pin_cts = _cts;
  _serial.rx_buff = _rx_buffer;
  _serial.rx_head = 0;
  _serial.rx_tail = 0;
  _serial.tx_buff = _tx_buffer;
  _serial.tx_head = 0;
  _serial.tx_tail = 0;
  _serial.rx_context = this;
  _serial.rx_pending_callback = _rx_pending_irq;
  _serial.rx_pending = 0;
}

void Uart::configForLowPower(void)
{
#if (defined(HAL_PWR_MODULE_ENABLED) || (defined(USE_HAL_PWR_MODULE) && (USE_HAL_PWR_MODULE == 1))) && \
    (defined(UART_IT_WUF) || defined(LPUART1_BASE))
  // Reconfigure properly Serial instance to use HSI as clock source
  end();
  uart_config_lowpower(&_serial);
  begin(_baud, _config);
#endif
}

// Actual interrupt handlers //////////////////////////////////////////////////////////////

void Uart::_rx_complete_irq(serial_t *obj)
{
  // No Parity error, read byte and store it in the buffer if there is room
  unsigned char c;

  if (uart_getc(obj, &c) == 0) {

    rx_buffer_index_t i = (unsigned int)(obj->rx_head + 1) % SERIAL_RX_BUFFER_SIZE;

    // if we should be storing the received character into the location
    // just before the tail (meaning that the head would advance to the
    // current location of the tail), we're about to overflow the buffer
    // and so we don't write the character or advance the head.
    if (i != obj->rx_tail) {
      obj->rx_buff[obj->rx_head] = c;
      obj->rx_head = i;

      Uart *uart = static_cast<Uart *>(obj->rx_context);
      if (uart->_ready && uart->_receiveCallback) {
        if (__get_IPSR() == (static_cast<uint32_t>(obj->irq) + 16U)) {
          uart->_receiveCallback();
        } else {
          // TX polling can service RX outside this UART's interrupt.
          const uint32_t primask = core_critical_enter();
          ++obj->rx_pending;
          NVIC_SetPendingIRQ(obj->irq);
          core_critical_exit(primask);
        }
      }
    }
  }
}

void Uart::_rx_pending_irq(serial_t *obj)
{
  Uart *uart = static_cast<Uart *>(obj->rx_context);
  const uint32_t primask = core_critical_enter();
  const uint32_t pending = obj->rx_pending;
  obj->rx_pending = 0;
  core_critical_exit(primask);

  if (uart->_ready && uart->_receiveCallback) {
    for (uint32_t count = 0; count < pending; ++count) {
      uart->_receiveCallback();
    }
  }
}

// Actual interrupt handlers //////////////////////////////////////////////////

int Uart::_tx_complete_irq(serial_t *obj)
{
  size_t remaining_data;
  // previous HAL transfer is finished, move tail pointer accordingly
  obj->tx_tail = (obj->tx_tail + obj->tx_size) % SERIAL_TX_BUFFER_SIZE;

  // If buffer is not empty (head != tail), send remaining data
  if (obj->tx_head != obj->tx_tail) {
    remaining_data = (SERIAL_TX_BUFFER_SIZE + obj->tx_head - obj->tx_tail)
                     % SERIAL_TX_BUFFER_SIZE;
    // Limit the next transmission to the buffer end
    // because HAL is not able to manage rollover
    obj->tx_size = min(remaining_data,
                       (size_t)(SERIAL_TX_BUFFER_SIZE - obj->tx_tail));
    uart_attach_tx_callback(obj, _tx_complete_irq, obj->tx_size);
    return -1;
  }

  return 0;
}

// Public Methods //////////////////////////////////////////////////////////////

void Uart::begin(unsigned long baud, uint16_t config)
{
#if defined(USE_HALV2_DRIVER)
  hal_uart_word_length_t databits = HAL_UART_WORD_LENGTH_8_BIT;
  hal_uart_stop_bits_t stopbits = HAL_UART_STOP_BIT_1;
  hal_uart_parity_t parity = HAL_UART_PARITY_NONE;

  /* First manage parity which influences the number of data bits */
  if ((config & SERIAL_PARITY_MASK) == SERIAL_PARITY_ODD) {
    parity = HAL_UART_PARITY_ODD;
  } else if ((config & SERIAL_PARITY_MASK) == SERIAL_PARITY_EVEN) {
    parity = HAL_UART_PARITY_EVEN;
  }

  // Manage databits
  switch (config & SERIAL_DATA_MASK) {
#if defined(HAL_UART_WORD_LENGTH_7_BIT)
    case SERIAL_DATA_6:
      // Only 6 bits with parity supported
      if (parity != HAL_UART_PARITY_NONE) {
        databits = HAL_UART_WORD_LENGTH_7_BIT;
      } else {
        Error_Handler();
      }
      break;
#endif /* HAL_UART_WORD_LENGTH_7_BIT */
    case SERIAL_DATA_7:
      // 7 bits with or without parity
      if (parity != HAL_UART_PARITY_NONE) {
        databits = HAL_UART_WORD_LENGTH_8_BIT;
      } else {
#ifdef HAL_UART_WORD_LENGTH_7_BIT
        databits = HAL_UART_WORD_LENGTH_7_BIT;
#else
        Error_Handler();
#endif
      }
      break;
    case SERIAL_DATA_8:
      // 8 bits with or without parity
      if (parity != HAL_UART_PARITY_NONE) {
        databits = HAL_UART_WORD_LENGTH_9_BIT;
      } else {
        databits = HAL_UART_WORD_LENGTH_8_BIT;
      }
      break;
    default:
      Error_Handler();
      break;
  }

  if ((config & SERIAL_STOP_BIT_MASK) == SERIAL_STOP_BIT_2) {
    stopbits = HAL_UART_STOP_BIT_2;
  }
#else
  uint32_t databits = UART_WORDLENGTH_8B;
  uint32_t stopbits = UART_STOPBITS_1;
  uint32_t parity = UART_PARITY_NONE;

  /* First manage parity which influences the number of data bits */
  if ((config & SERIAL_PARITY_MASK) == SERIAL_PARITY_ODD) {
    parity = UART_PARITY_ODD;
  } else if ((config & SERIAL_PARITY_MASK) == SERIAL_PARITY_EVEN) {
    parity = UART_PARITY_EVEN;
  }

  // Manage databits
  switch (config & SERIAL_DATA_MASK) {
#if defined(UART_WORDLENGTH_7B)
    case SERIAL_DATA_6:
      // Only 6 bits with parity supported
      if (parity != UART_PARITY_NONE) {
        databits = UART_WORDLENGTH_7B;
      } else {
        Error_Handler();
      }
      break;
#endif /* UART_WORDLENGTH_7B */
    case SERIAL_DATA_7:
      // 7 bits with or without parity
      if (parity != UART_PARITY_NONE) {
        databits = UART_WORDLENGTH_8B;
      } else {
#ifdef UART_WORDLENGTH_7B
        databits = UART_WORDLENGTH_7B;
#else
        Error_Handler();
#endif
      }
      break;
    case SERIAL_DATA_8:
      // 8 bits with or without parity
      if (parity != UART_PARITY_NONE) {
        databits = UART_WORDLENGTH_9B;
      } else {
        databits = UART_WORDLENGTH_8B;
      }
      break;
    default:
      Error_Handler();
      break;
  }

  if ((config & SERIAL_STOP_BIT_MASK) == SERIAL_STOP_BIT_2) {
    stopbits = UART_STOPBITS_2;
  }
#endif /* USE_HALV2_DRIVER */
  _baud = baud;
  _config = config;

  _ready = uart_init(&_serial, (uint32_t)baud, databits, parity, stopbits, _rx_invert, _tx_invert, _data_invert);
  if (_ready) {
    enableHalfDuplexRx();
    uart_attach_rx_callback(&_serial, _rx_complete_irq);
  }
}

void Uart::end()
{
  const uint32_t primask = core_critical_enter();
  _ready = false;
  _serial.rx_pending = 0;
  core_critical_exit(primask);

  // wait for transmission of outgoing data
  flush(TX_TIMEOUT);

  uart_deinit(&_serial);

  // clear any received data
  _serial.rx_head = _serial.rx_tail;
}

void Uart::onReceive(callback_function_t callback)
{
  const uint32_t primask = core_critical_enter();
  _receiveCallback.swap(callback);
  _serial.rx_pending = 0;
  core_critical_exit(primask);
}

int Uart::available(void)
{
  return ((unsigned int)(SERIAL_RX_BUFFER_SIZE + _serial.rx_head - _serial.rx_tail)) % SERIAL_RX_BUFFER_SIZE;
}

int Uart::peek(void)
{
  if (_serial.rx_head == _serial.rx_tail) {
    return -1;
  } else {
    return _serial.rx_buff[_serial.rx_tail];
  }
}

int Uart::read(void)
{
  enableHalfDuplexRx();
  // if the head isn't ahead of the tail, we don't have any characters
  if (_serial.rx_head == _serial.rx_tail) {
    return -1;
  } else {
    unsigned char c = _serial.rx_buff[_serial.rx_tail];
    _serial.rx_tail = (rx_buffer_index_t)(_serial.rx_tail + 1) % SERIAL_RX_BUFFER_SIZE;
    return c;
  }
}

int Uart::availableForWrite(void)
{
  tx_buffer_index_t head = _serial.tx_head;
  tx_buffer_index_t tail = _serial.tx_tail;

  if (head >= tail) {
    return SERIAL_TX_BUFFER_SIZE - 1 - head + tail;
  }
  return tail - head - 1;
}

void Uart::flush()
{
  flush(0);
}

void Uart::flush(uint32_t timeout)
{
  // If we have never written a byte, no need to flush. This special
  // case is needed since there is no way to force the TXC (transmit
  // complete) bit to 1 during initialization
  if (_written) {
    uint32_t tickstart = HAL_GetTick();
    while ((_serial.tx_head != _serial.tx_tail)) {
      // the interrupt handler will free up space for us, unless it can't
      // be executed: then process its events here
      if (uart_irq_poll(&_serial) == UART_IRQ_UNAVAILABLE) {
        // nothing can make the transmission progress, don't wait for ever
        break;
      }
      // Only manage timeout if any
      if ((timeout != 0) && ((HAL_GetTick() - tickstart) >= timeout)) {
        // Discard the pending transmit data, except the bytes of the HAL
        // transfer in progress: it can't be cancelled, and its completion
        // moves tail by tx_size. Doing it atomically as the TX complete IRQ
        // may end this transfer and start the next one at any time.
        // PRIMASK is restored (not unconditionally enabled) as flush() may be
        // called with interrupts already disabled.
        uint32_t primask = __get_PRIMASK();
        __disable_irq();
        if (serial_tx_active(&_serial)) {
          _serial.tx_head = (_serial.tx_tail + _serial.tx_size) % SERIAL_TX_BUFFER_SIZE;
        } else {
          _serial.tx_head = _serial.tx_tail;
        }
        __set_PRIMASK(primask);
        break;
      }
    }
    // If we get here, nothing is queued anymore (DRIE is disabled) and
    // the hardware finished transmission (TXC is set).
  }
}

size_t Uart::waitTxSpace(void)
{
  size_t space;
  // If the output buffer is full, there's nothing for it other than to
  // wait for the interrupt handler to free space
  while ((space = availableForWrite()) == 0) {
    // The interrupt handler will free up space for us, unless it can't be
    // executed: then process its events here
    if (uart_irq_poll(&_serial) == UART_IRQ_UNAVAILABLE) {
      break;
    }
  }
  return space;
}

size_t Uart::write(const uint8_t *buffer, size_t size)
{
  size_t ret = size;
  // If begin() never brought the hardware up (e.g. the requested baud
  // rate can't be reached from the configured kernel clock), the TX
  // interrupt this function waits on below will never fire. Bail out
  // instead of spinning forever once the TX buffer fills up.
  if (!_ready) {
    ret = 0;
  } else {
    _written = true;
    if (isHalfDuplex()) {
      if (_rx_enabled) {
        _rx_enabled = false;
        uart_enable_tx(&_serial);
      }
    }

    size_t size_intermediate;
    size_t available = availableForWrite();
    if (available == 0) {
      available = waitTxSpace();
    }
    size_t available_till_buffer_end = SERIAL_TX_BUFFER_SIZE - _serial.tx_head;

    // HAL doesn't manage rollover, so split transfer till end of TX buffer
    // Also, split transfer according to available space in buffer
    while ((available != 0) && ((size > available_till_buffer_end) || (size > available))) {
      size_intermediate = min(available, available_till_buffer_end);
      write(buffer, size_intermediate);
      size -= size_intermediate;
      buffer += size_intermediate;
      available = waitTxSpace();
      available_till_buffer_end = SERIAL_TX_BUFFER_SIZE - _serial.tx_head;
    }

    if (available == 0) {
      // The TX interrupt can't free space and can't be polled: drop the
      // remaining data instead of waiting for ever
      ret -= size;
      size = 0;
    }

    // Copy data to buffer. Take into account rollover if necessary.
    if (_serial.tx_head + size <= SERIAL_TX_BUFFER_SIZE) {
      memcpy(&_serial.tx_buff[_serial.tx_head], buffer, size);
    } else {
      // memcpy till end of buffer then continue memcpy from beginning of buffer
      size_intermediate = SERIAL_TX_BUFFER_SIZE - _serial.tx_head;
      memcpy(&_serial.tx_buff[_serial.tx_head], buffer, size_intermediate);
      memcpy(&_serial.tx_buff[0], buffer + size_intermediate,
             size - size_intermediate);
    }

    // Moving the head and starting the transfer must be atomic: if the TX
    // complete IRQ drained the buffer in between, a transfer would be started
    // from an empty buffer and stale data would be sent again.
    // PRIMASK is restored (not unconditionally enabled) as write() may be
    // called with interrupts already disabled.
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    // Data are copied to buffer, move head pointer accordingly
    _serial.tx_head = (_serial.tx_head + size) % SERIAL_TX_BUFFER_SIZE;

    // Transfer data with HAL only is there is no TX data transfer ongoing
    // otherwise, data transfer will be done asynchronously from callback
    if (!serial_tx_active(&_serial) && (_serial.tx_head != _serial.tx_tail)) {
      size_t pending = (SERIAL_TX_BUFFER_SIZE + _serial.tx_head - _serial.tx_tail)
                       % SERIAL_TX_BUFFER_SIZE;
      // note: tx_size correspond to size of HAL data transfer,
      // not the total amount of data in the buffer.
      // Limit the transmission to the buffer end because HAL is not able
      // to manage rollover, the remaining is sent from the callback.
      _serial.tx_size = min(pending, (size_t)(SERIAL_TX_BUFFER_SIZE - _serial.tx_tail));
      uart_attach_tx_callback(&_serial, _tx_complete_irq, _serial.tx_size);
    }

    __set_PRIMASK(primask);
  }
  /* Return 0 if not ready, else the number of bytes queued */
  return ret;
}

size_t Uart::write(uint8_t c)
{
  uint8_t buff = c;
  return write(&buff, 1);
}

void Uart::setRx(pin_size_t _rx)
{
  _serial.pin_rx = digitalPinToPinName(_rx);
}

void Uart::setTx(pin_size_t _tx)
{
  _serial.pin_tx = digitalPinToPinName(_tx);
}

void Uart::setRx(PinName _rx)
{
  _serial.pin_rx = _rx;
}

void Uart::setTx(PinName _tx)
{
  _serial.pin_tx = _tx;
}

void Uart::setRts(pin_size_t _rts)
{
  _serial.pin_rts = digitalPinToPinName(_rts);
}

void Uart::setCts(pin_size_t _cts)
{
  _serial.pin_cts = digitalPinToPinName(_cts);
}

void Uart::setRtsCts(pin_size_t _rts, pin_size_t _cts)
{
  _serial.pin_rts = digitalPinToPinName(_rts);
  _serial.pin_cts = digitalPinToPinName(_cts);
}

void Uart::setRts(PinName _rts)
{
  _serial.pin_rts = _rts;
}

void Uart::setCts(PinName _cts)
{
  _serial.pin_cts = _cts;
}

void Uart::setRtsCts(PinName _rts, PinName _cts)
{
  _serial.pin_rts = _rts;
  _serial.pin_cts = _cts;
}

void Uart::setHalfDuplex(void)
{
  _serial.pin_rx = NC;
}

bool Uart::isHalfDuplex(void) const
{
  return _serial.pin_rx == NC;
}

void Uart::enableHalfDuplexRx(void)
{
  if (isHalfDuplex()) {
    // In half-duplex mode we have to wait for all TX characters to
    // be transmitted before we can receive data.
    flush();
    if (!_rx_enabled) {
      _rx_enabled = true;
      uart_enable_rx(&_serial);
    }
  }
}

void Uart::setRxInvert(void)
{
  _rx_invert = true;
}

void Uart::setTxInvert(void)
{
  _tx_invert = true;
}

void Uart::setDataInvert(void)
{
  _data_invert = true;
}

#endif // HAL_UART_MODULE_ENABLED && !HAL_UART_MODULE_ONLY
