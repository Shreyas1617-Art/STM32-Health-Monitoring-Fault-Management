/**
 * @brief contains IRQ MACROS INTIALIZATION AND FUNCTION PROTOTYPES
 */
#ifndef A08782D2_9225_495B_855C_DF94848E8FC6
#define A08782D2_9225_495B_855C_DF94848E8FC6

#include "mcu.h"
#include "FreeRTOSConfig.h"

#define IRQ_ADC_PRIORITY   ((uint32_t)configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 0)
#define IRQ_EXTI15_10_PRIORITY ((uint32_t)configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 0)

#define IRQ_I2C1_EV_PRIORITY ((uint32_t)configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY +1);
#define IRQ_TIM5_PRIORITY ((uint32_t)configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY +2);

/**
 * @brief configures the priority levels for various types IRQs by setting up the priorities 
 * in NVIC.
 */

void irq_set_priorities(void);
#endif /* A08782D2_9225_495B_855C_DF94848E8FC6 */
