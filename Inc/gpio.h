#ifndef GPIO_H
#define GPIO_H
#include "stm32.h"

void gpio_init(void);
void toggle_PC13(void);
void delay(int d);
void write(GPIO_TypeDef* port, uint32_t pin, uint8_t value);
#endif
