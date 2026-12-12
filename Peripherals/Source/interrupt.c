/**
 * @brief Configures the IRQ levels for the system by configuring it in NVIC FOR specific interrupts
 */
#include "interrupt.h"

void irq_set_priorities(void)
{
    NVIC_SetPriority(ADC_IRQn, IRQ_ADC_PRIORITY);
    NVIC_SetPriority(EXTI15_10_IRQn, IRQ_EXTI15_10_PRIORITY);

    //Sensirion sensor and timer settings
    NVIC_SetPriority(I2C1_EV_IRQn ,IRQ_I2C1_EV_PRIORITY);
    NVIC_SetPriority(TIM5_IRQn , IRQ_TIM5_PRIORITY);

    //Modbus
    NVIC_SetPriority(USART2_IRQn ,  IRQ_USART2_PRIORITY );

    // FRAM
    NVIC_SetPriority(SPI1_IRQn, IRQ_SPI1_PRIORITY);
    NVIC_SetPriority(DMA2_Stream2_IRQn, IRQ_DMA2_STREAM2_PRIORITY);
    NVIC_SetPriority(DMA2_Stream3_IRQn, IRQ_DMA2_STREAM3_PRIORITY);
    
}