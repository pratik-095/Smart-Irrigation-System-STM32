#include "stm32.h"
#include "exti.h"

volatile uint8_t mode = 0;

void exti_init(void)
{
	RCC->APB2ENR |= (1U << 0);
    AFIO->EXTICR1 &= ~(0xF << 0);
    AFIO->EXTICR1 |=  (0x1 << 0);
    EXTI->IMR |= (1U << 0);
    EXTI->RTSR &= ~(1U << 0);
    EXTI->FTSR |= (1U << 0);
    NVIC_ISER0 |= (1U << 6);
}


void EXTI0_IRQHandler(void)
{
    if(EXTI->PR & (1U << 0))
    {
        for(volatile int i = 0; i < 50000; i++);

        if(!(GPIOB->IDR & (1U << 0)))
        {
            mode++;
            if(mode > 2)
            {
                mode = 0;
            }
        }

        EXTI->PR |= (1U << 0);
    }
}

