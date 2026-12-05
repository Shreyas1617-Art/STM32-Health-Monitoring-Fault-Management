/**
 * @brief function protypes for managing EXTI.
 */

#include "exti.h"
#include "rcc_clock_defs.h"


void exti_set_source(exti_gpio_port_e port , exti_source_e pin )
{
    uint32_t shift = ((uint32_t)pin % 4U) * 4U;
    uint32_t exticr_index = (uint32_t)pin >> 2U;

    RCC_SYSCFG_CLK_ENABLE();
    SYSCFG->EXTICR[exticr_index] &= ~(0x0FUL << shift);
    SYSCFG->EXTICR[exticr_index] |= ((uint32_t)port << shift);

}
void exti_set_trigger_edge(exti_source_e pin , exti_trigger_e trigger)
{
    if(EXTI_TRIGGER_RISING == trigger)
    {
        EXTI->RTSR |= (1<< pin);
        EXTI->FTSR &= ~(1 <<pin);
    }
    else if(EXTI_TRIGGER_FALLING == trigger )
    {
        EXTI->RTSR &= ~(1<< pin);
        EXTI->FTSR |= (1 <<pin);
    }
    else
    {
        EXTI->RTSR |= (1<< pin);
        EXTI->FTSR |= (1 <<pin);
    }

}
void exti_enable_irq(exti_source_e source, IRQn_Type irq_num)
{
    EXTI->IMR |= (1 << source);
    NVIC_EnableIRQ(irq_num);

}
void exti_disable_irq(exti_source_e source , IRQn_Type irq_num)
{
    EXTI->IMR &= ~(1 << source);
    NVIC_DisableIRQ(irq_num);

}

