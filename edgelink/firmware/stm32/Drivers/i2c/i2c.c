#include "i2c.h"
#include "stm32f446xx.h"
#include <stdbool.h>

#define I2C_CR1_PE       (1U << 0)
#define I2C_CR1_START    (1U << 8)
#define I2C_CR1_STOP     (1U << 9)
#define I2C_CR1_ACK      (1U << 10)
#define I2C_CR1_SWRST    (1U << 15)
#define I2C_CR1_POS      (1U << 11)
#define I2C_SR1_SB       (1U << 0)
#define I2C_SR1_ADDR     (1U << 1)
#define I2C_SR1_BTF      (1U << 2)
#define I2C_SR1_RXNE     (1U << 6)
#define I2C_SR1_TXE      (1U << 7)
#define I2C_SR1_BERR     (1U << 8)
#define I2C_SR1_ARLO     (1U << 9)
#define I2C_SR1_AF       (1U << 10)
#define I2C_SR1_OVR      (1U << 11)
#define I2C_SR1_ERRORS   (I2C_SR1_BERR | I2C_SR1_ARLO | I2C_SR1_AF | I2C_SR1_OVR)
#define I2C_TIMEOUT      100000U

static I2C_Status wait_sr1(uint32_t mask)
{
    for (uint32_t n = 0; n < I2C_TIMEOUT; ++n) {
        uint32_t sr1 = I2C1->SR1;
        if (sr1 & I2C_SR1_ERRORS) {
            I2C1->SR1 &= ~I2C_SR1_ERRORS;
            return (sr1 & I2C_SR1_AF) ? I2C_ERR_NACK : I2C_ERR_BUS;
        }
        if (sr1 & mask) return I2C_OK;
    }
    return I2C_ERR_TIMEOUT;
}

static void stop_bus(void)
{
    I2C1->CR1 |= I2C_CR1_STOP;
    I2C1->CR1 |= I2C_CR1_ACK;
}

static I2C_Status send_address(uint8_t address, bool read, uint32_t rx_len)
{
    I2C1->CR1 |= I2C_CR1_START;
    I2C_Status status = wait_sr1(I2C_SR1_SB);
    if (status != I2C_OK) {
        if (!(I2C1->SR1 & I2C_SR1_ARLO)) {
            I2C1->CR1 |= I2C_CR1_STOP;
        }
        I2C1->CR1 |= I2C_CR1_ACK;
        return status;
    }

    I2C1->DR = ((uint32_t)address << 1) | (read ? 1U : 0U);
    status = wait_sr1(I2C_SR1_ADDR);
    if (status != I2C_OK) {
        if (!(I2C1->SR1 & I2C_SR1_ARLO)) {
            I2C1->CR1 |= I2C_CR1_STOP;
        }
        I2C1->CR1 |= I2C_CR1_ACK;
        return status;
    }

    if (!read) {
        (void)I2C1->SR1;
        (void)I2C1->SR2;
        return I2C_OK;
    }

    if (rx_len == 1U) {
        /* STM32F4 single-byte master receive: NACK + STOP before clearing ADDR. */
        I2C1->CR1 &= ~I2C_CR1_ACK;
        (void)I2C1->SR1;
        (void)I2C1->SR2;
        I2C1->CR1 |= I2C_CR1_STOP;
    } else if (rx_len == 2U) {
        /* STM32F4 two-byte master receive: ACK + POS, clear ADDR, then clear ACK. */
        I2C1->CR1 |= I2C_CR1_ACK | I2C_CR1_POS;
        (void)I2C1->SR1;
        (void)I2C1->SR2;
        I2C1->CR1 &= ~I2C_CR1_ACK;
    } else {
        /* 3+ byte receive: keep ACK asserted; caller NACKs/STOPS before final byte. */
        I2C1->CR1 &= ~I2C_CR1_POS;
        I2C1->CR1 |= I2C_CR1_ACK;
        (void)I2C1->SR1;
        (void)I2C1->SR2;
    }

    return I2C_OK;
}

static void recovery_delay(void)
{
    for (volatile uint32_t n = 0; n < 400U; ++n) { }
}

static void recover_i2c_bus(void)
{
    const uint32_t scl = 1U << 8;
    const uint32_t sda = 1U << 9;

    GPIOB->ODR |= scl | sda;
    GPIOB->OTYPER |= scl | sda;
    GPIOB->MODER = (GPIOB->MODER & ~((3U << 16) | (3U << 18))) |
                   (1U << 16) | (1U << 18);
    recovery_delay();

    if ((GPIOB->IDR & sda) == 0U) {
        for (unsigned int i = 0; i < 9U; ++i) {
            GPIOB->ODR &= ~scl;
            recovery_delay();
            GPIOB->ODR |= scl;
            recovery_delay();
        }
        GPIOB->ODR &= ~scl;
        recovery_delay();
        GPIOB->ODR &= ~sda;
        recovery_delay();
        GPIOB->ODR |= scl;
        recovery_delay();
        GPIOB->ODR |= sda;
        recovery_delay();
    }
}

void I2C1_Init(void)
{
    RCC->AHB1ENR |= 1U << 1; /* GPIOB */

    recover_i2c_bus();
    GPIOB->MODER = (GPIOB->MODER & ~((3U << 16) | (3U << 18))) |
                   (2U << 16) | (2U << 18);
    GPIOB->OTYPER |= (1U << 8) | (1U << 9);
    GPIOB->OSPEEDR = (GPIOB->OSPEEDR & ~((3U << 16) | (3U << 18))) |
                     (1U << 16) | (1U << 18);
    GPIOB->PUPDR &= ~((3U << 16) | (3U << 18)); /* Use proper external I2C pull-ups */
    GPIOB->AFR[1] = (GPIOB->AFR[1] & ~((0xFU << 0) | (0xFU << 4))) |
                    (4U << 0) | (4U << 4); /* AF4 I2C1 */

    RCC->APB1ENR |= 1U << 21; /* I2C1 */

    I2C1->CR1 = I2C_CR1_SWRST;
    I2C1->CR1 = 0;
    I2C1->CR2 = 45U; /* PCLK1 = 45 MHz */
    I2C1->CCR = 225U; /* Standard mode, 100 kHz */
    I2C1->TRISE = 46U;
    I2C1->CR1 = I2C_CR1_PE | I2C_CR1_ACK;
}

I2C_Status I2C1_WriteReg(uint8_t address, uint8_t reg, uint8_t value)
{
    I2C_Status status = send_address(address, false, 0U);
    if (status == I2C_OK) {
        I2C1->DR = reg;
        status = wait_sr1(I2C_SR1_TXE);
    }
    if (status == I2C_OK) {
        I2C1->DR = value;
        status = wait_sr1(I2C_SR1_BTF);
    }
    stop_bus();
    return status;
}

I2C_Status I2C1_ReadReg(uint8_t address, uint8_t reg, uint8_t *value)
{
    if (value == 0) return I2C_ERR_BUS;

    I2C_Status status = send_address(address, false, 0U);
    if (status == I2C_OK) {
        I2C1->DR = reg;
        status = wait_sr1(I2C_SR1_BTF);
    }
    if (status == I2C_OK) status = send_address(address, true, 1U);
    if (status == I2C_OK) {
        status = wait_sr1(I2C_SR1_RXNE);
        if (status == I2C_OK) *value = (uint8_t)I2C1->DR;
    }
    I2C1->CR1 |= I2C_CR1_ACK;
    if (status != I2C_OK) stop_bus();
    return status;
}
