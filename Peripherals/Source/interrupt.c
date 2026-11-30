/**
 * @brief Configures the IRQ levels for the system by configuring it in NVIC FOR specific interrupts
 */
#include "interrupt.h"

void irq_set_priorities(void)
{
    NVIC_SetPriority(ADC_IRQn, IRQ_ADC_PRIORITY);
}