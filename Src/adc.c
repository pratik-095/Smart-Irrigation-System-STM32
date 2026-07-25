#include "stm32.h"
#include <stdint.h>
#include "adc.h"

void adc_init(void)
{
    RCC->APB2ENR |= (1<<2);
    RCC->APB2ENR |= (1<<9);

    RCC->CFGR |= (2<<14);

    GPIOA->CRL &= ~(0xF<<0);

    ADC1->SMPR2 |= (7<<0);

    ADC1->SQR1 = 0;
    ADC1->SQR2 = 0;
    ADC1->SQR3 = 0;

    ADC1->CR2 |= (1<<0);

    for(volatile int i=0;i<10000;i++);

    ADC1->CR2 |= (1<<3);
    while(ADC1->CR2 & (1<<3));

    ADC1->CR2 |= (1<<2);
    while(ADC1->CR2 & (1<<2));

    ADC1->CR2 |= (7<<17);
    ADC1->CR2 |= (1<<20);
}


uint16_t adc_read(void)
{
    ADC1->CR2 |= (1U << 22);

    while(!(ADC1->SR & (1U << 1)));

    uint16_t result = ADC1->DR;

    GPIOC->ODR ^= (1<<13);

    return result;
}
//uint16_t adc_read(void)
//{
//    ADC1->CR2 |= (1U << 22);
//    while(!(ADC1->SR & (1U << 1)));
//    return (uint16_t)ADC1->DR;
//}
