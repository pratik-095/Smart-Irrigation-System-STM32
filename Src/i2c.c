#include "i2c.h"

void i2c_init(void)
{
    RCC->APB2ENR |= (1U << 3);
    RCC->APB2ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 21);
    GPIOB->CRL &= ~(0xFF << 24);
    GPIOB->CRL |= (0xF << 24);
    GPIOB->CRL |= (0xF << 28);
    I2C1->CR1 |= (1U << 15);
    I2C1->CR1 &= ~(1U << 15);
    I2C1->CR2 = 8;
    I2C1->CCR = 40;
    I2C1->TRISE = 9;
    I2C1->CR1 |= (1U << 0);
}

void i2c_start(void)
{
    I2C1->CR1 |= (1U << 8);
    while(!(I2C1->SR1 & (1U << 0)));
}

void i2c_send_address(uint8_t address)
{
    I2C1->DR = address;
    while(!(I2C1->SR1 & (1U << 1)));
    volatile uint32_t temp;
    temp = I2C1->SR1;
    temp = I2C1->SR2;

    (void)temp;
}

void i2c_write(uint8_t data)
{
    while(!(I2C1->SR1 & (1U << 7)));
    I2C1->DR = data;
    while(!(I2C1->SR1 & (1U << 2)));
}

void i2c_stop(void)
{
    I2C1->CR1 |= (1U << 9);
}
