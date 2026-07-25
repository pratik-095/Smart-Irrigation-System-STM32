#include "stm32.h"
#include <sys/types.h>
#include "gpio.h"

#define GPIO_PIN_RESET 0
#define GPIO_PIN_SET   1

void delay(int d){
    for(volatile int j=0; j<d; j++){
    for(volatile int i = 0; i < 3195; i++);
    }
}

void gpio_init(void){

RCC->APB2ENR |=(1<<2);
RCC->APB2ENR |= (1U << 3);
RCC->APB2ENR |= (1U<<4);
GPIOA->CRL &= ~(0xF << 0);
GPIOB->CRL &= ~(0xF << 0);
GPIOB->CRL |=  (0x8 << 0);
GPIOB->ODR |= (1U << 0);
GPIOC->CRH &= ~(0xF << 20);
GPIOC->CRH |=  (0x2 << 20);
}

void toggle_PC13(void){
    GPIOC->ODR ^= (1U << 13);
    delay(5);
}
void write(GPIO_TypeDef* port, uint32_t pin, uint8_t value){
    if(value  ==  GPIO_PIN_SET){
        port->BSRR = (1U << pin);
    }
    else if(value == GPIO_PIN_RESET){
        port->BRR = (1U << pin);
    }

}



