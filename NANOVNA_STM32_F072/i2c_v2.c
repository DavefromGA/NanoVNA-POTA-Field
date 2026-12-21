/*
 * Copyright (c) 2019-2020, Dmitry (DiSlord) dislordlive@gmail.com
 * All rights reserved.
 *
 * This is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * The software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GNU Radio; see the file COPYING.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street,
 * Boston, MA 02110-1301, USA.
 */

#define VNA_I2C                         I2C1
#define I2C_CR2_SADD_7BIT_SHIFT         1
#define I2C_CR2_NBYTES_SHIFT            16

void i2c_set_timings(uint32_t timings) {
  VNA_I2C->CR1&=~I2C_CR1_PE;
  VNA_I2C->TIMINGR = timings;
  VNA_I2C->CR1|= I2C_CR1_PE;
}

#ifdef DT_FIELD
//------------------------------------------------------------------------------
// Field build: an I2C bus that cannot hang the start.
// If the unit resets in the middle of an I2C transfer (a bouncing power switch, a quick
// off and on), the Si5351 or the codec can be left holding SDA low, waiting for clocks
// that never come. The first write in si5351_init() then waited for the bus for ever:
// a black screen and no USB. Now the bus is freed before the I2C block is switched on
// (up to 9 clocks on SCL, then a STOP), and every wait has a time limit: on a timeout
// the I2C block is reset and the bus freed again, and the transfer reports failure.
//------------------------------------------------------------------------------
#define I2C_SCL_BIT   (1U << GPIOB_I2C1_SCL)
#define I2C_SDA_BIT   (1U << GPIOB_I2C1_SDA)
#define I2C_TIMEOUT   200000U            // loop passes, some tens of ms: a byte takes well under 0.1 ms
static void i2c_half_bit(void) { for (volatile int d = 0; d < 60; d++); }   // about 5 us at 48 MHz
uint16_t i2c_timeouts;                   // shown on About (start report)
uint8_t i2c_freed_at_start;
static bool i2c_bus_recover(void) {
  uint32_t moder = GPIOB->MODER, otyper = GPIOB->OTYPER;
  uint32_t mask = (3U << (GPIOB_I2C1_SCL * 2)) | (3U << (GPIOB_I2C1_SDA * 2));
  GPIOB->BSRR = I2C_SCL_BIT | I2C_SDA_BIT;                         // both released (high)
  GPIOB->OTYPER = otyper | I2C_SCL_BIT | I2C_SDA_BIT;              // open drain, so a chip can still pull low
  GPIOB->MODER = (moder & ~mask) | (1U << (GPIOB_I2C1_SCL * 2)) | (1U << (GPIOB_I2C1_SDA * 2));   // plain outputs
  i2c_half_bit();
  bool was_held = !(GPIOB->IDR & I2C_SDA_BIT);
  for (int i = 0; i < 9 && !(GPIOB->IDR & I2C_SDA_BIT); i++) {     // a chip holds SDA: clock out its byte
    GPIOB->BRR = I2C_SCL_BIT; i2c_half_bit();
    GPIOB->BSRR = I2C_SCL_BIT; i2c_half_bit();
  }
  GPIOB->BRR = I2C_SCL_BIT; i2c_half_bit();                        // STOP: SDA rises while SCL is high
  GPIOB->BRR = I2C_SDA_BIT; i2c_half_bit();
  GPIOB->BSRR = I2C_SCL_BIT; i2c_half_bit();
  GPIOB->BSRR = I2C_SDA_BIT; i2c_half_bit();
  bool held = was_held;
  GPIOB->MODER = moder;                                            // back to the I2C block
  GPIOB->OTYPER = otyper;
  return held;
}
// Reset the I2C block and free the bus, keeping its timings: after a timeout
static void i2c_reset_bus(void) {
  uint32_t t = VNA_I2C->TIMINGR;
  VNA_I2C->CR1 = 0;
  if (i2c_timeouts < 0xFFFF) i2c_timeouts++;
  i2c_bus_recover();
  VNA_I2C->TIMINGR = t;
  VNA_I2C->CR1 = I2C_CR1_PE;
}
// Wait while cond holds; on a timeout reset the bus and leave the function with false
#define I2C_WAIT(cond) do { uint32_t _n = I2C_TIMEOUT; while (cond) if (!--_n) { i2c_reset_bus(); return false; } } while (0)

void i2c_start(void) {
  i2c_freed_at_start = i2c_bus_recover();   // before the I2C block owns the pins
  rccEnableI2C1(FALSE);
  i2c_set_timings(STM32_I2C_INIT_T);
}

// I2C TX only (compact version)
bool i2c_transfer(uint8_t addr, const uint8_t *w, size_t wn)
{
  I2C_WAIT(VNA_I2C->ISR & I2C_ISR_BUSY);                   // wait last transaction
  VNA_I2C->CR1|= I2C_CR1_PE;
  VNA_I2C->CR2 = (addr << I2C_CR2_SADD_7BIT_SHIFT) | (wn << I2C_CR2_NBYTES_SHIFT) | I2C_CR2_AUTOEND | I2C_CR2_START;
  do {
    I2C_WAIT((VNA_I2C->ISR & (I2C_ISR_TXE|I2C_ISR_NACKF)) == 0);
    if (VNA_I2C->ISR & I2C_ISR_NACKF) {VNA_I2C->CR1 = 0; return false;}  // NO ASK error
    VNA_I2C->TXDR = *w++;
  } while (--wn);
  return true;
}

// I2C TX and RX variant
bool i2c_receive(uint8_t addr, const uint8_t *w, size_t wn, uint8_t *r, size_t rn)
{
  I2C_WAIT(VNA_I2C->ISR & I2C_ISR_BUSY);                   // wait last transaction
  VNA_I2C->CR1|= I2C_CR1_PE;
  if (wn) {
    VNA_I2C->CR2 = (addr << I2C_CR2_SADD_7BIT_SHIFT) | (wn << I2C_CR2_NBYTES_SHIFT);
    if (rn == 0) VNA_I2C->CR2|= I2C_CR2_AUTOEND;
    VNA_I2C->CR2|= I2C_CR2_START;
    do {
      I2C_WAIT((VNA_I2C->ISR & (I2C_ISR_TXE|I2C_ISR_NACKF)) == 0);
      if (VNA_I2C->ISR & I2C_ISR_NACKF) {VNA_I2C->CR1 = 0; return false;}  // NO ASK error
      VNA_I2C->TXDR = *w++;
    } while (--wn);
  }

  if (rn) {
    I2C_WAIT(!(VNA_I2C->ISR & I2C_ISR_TC));                // wait transfer completion if need
    VNA_I2C->CR2 = (addr << I2C_CR2_SADD_7BIT_SHIFT) | (rn << I2C_CR2_NBYTES_SHIFT) | I2C_CR2_RD_WRN;
    VNA_I2C->CR2|= I2C_CR2_START | I2C_CR2_AUTOEND;   // start transfer
    do {
      I2C_WAIT((VNA_I2C->ISR & (I2C_ISR_RXNE|I2C_ISR_NACKF)) == 0);
      if (VNA_I2C->ISR & I2C_ISR_NACKF) {VNA_I2C->CR1 = 0; return false;}  // NO ASK error
      *r++ = VNA_I2C->RXDR;
    } while (--rn);
  }
  return true;
}
#else

void i2c_start(void) {
  rccEnableI2C1(FALSE);
  i2c_set_timings(STM32_I2C_INIT_T);
}

// I2C TX only (compact version)
bool i2c_transfer(uint8_t addr, const uint8_t *w, size_t wn)
{
  //if (wn == 0) return false;
  while(VNA_I2C->ISR & I2C_ISR_BUSY); // wait last transaction
  VNA_I2C->CR1|= I2C_CR1_PE;
  VNA_I2C->CR2 = (addr << I2C_CR2_SADD_7BIT_SHIFT) | (wn << I2C_CR2_NBYTES_SHIFT) | I2C_CR2_AUTOEND | I2C_CR2_START;
  do {
    while ((VNA_I2C->ISR & (I2C_ISR_TXE|I2C_ISR_NACKF)) == 0);
    if (VNA_I2C->ISR & I2C_ISR_NACKF) {VNA_I2C->CR1 = 0; return false;}  // NO ASK error
    VNA_I2C->TXDR = *w++;
  } while (--wn);
  return true;
}

// I2C TX and RX variant
bool i2c_receive(uint8_t addr, const uint8_t *w, size_t wn, uint8_t *r, size_t rn)
{
  while(VNA_I2C->ISR & I2C_ISR_BUSY); // wait last transaction
  VNA_I2C->CR1|= I2C_CR1_PE;
  if (wn) {
    VNA_I2C->CR2 = (addr << I2C_CR2_SADD_7BIT_SHIFT) | (wn << I2C_CR2_NBYTES_SHIFT);
    if (rn == 0) VNA_I2C->CR2|= I2C_CR2_AUTOEND;
    VNA_I2C->CR2|= I2C_CR2_START;
    do {
      while ((VNA_I2C->ISR & (I2C_ISR_TXE|I2C_ISR_NACKF)) == 0);
      if (VNA_I2C->ISR & I2C_ISR_NACKF) {VNA_I2C->CR1 = 0; return false;}  // NO ASK error
      VNA_I2C->TXDR = *w++;
    } while (--wn);
  }

  if (rn) {
    while (!(VNA_I2C->ISR & I2C_ISR_TC)); // wait transfer completion if need
    VNA_I2C->CR2 = (addr << I2C_CR2_SADD_7BIT_SHIFT) | (rn << I2C_CR2_NBYTES_SHIFT) | I2C_CR2_RD_WRN;
    VNA_I2C->CR2|= I2C_CR2_START | I2C_CR2_AUTOEND;   // start transfer
    //VNA_I2C->CR2|= I2C_CR2_AUTOEND; // important to do it afterwards to do a proper repeated start!
    do {
      while((VNA_I2C->ISR & (I2C_ISR_RXNE|I2C_ISR_NACKF)) == 0);
      if (VNA_I2C->ISR & I2C_ISR_NACKF) {VNA_I2C->CR1 = 0; return false;}  // NO ASK error
      *r++ = VNA_I2C->RXDR;
    } while (--rn);
  }
  return true;
}

#endif
