#ifndef EXTI_H
#define EXTI_H

#include "stm32.h"
#include <stdint.h>

extern volatile uint8_t mode;

void exti_init(void);

#endif
