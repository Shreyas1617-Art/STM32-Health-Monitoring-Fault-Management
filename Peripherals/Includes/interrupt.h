/**
 * @brief contains IRQ MACROS INTIALIZATION AND FUNCTION PROTOTYPES
 */
#ifndef A08782D2_9225_495B_855C_DF94848E8FC6
#define A08782D2_9225_495B_855C_DF94848E8FC6

#include "mcu.h"
#include "FreeRTOSConfig.h"

// ADC interrupt priority, critical for temperature sensing
#define IRQ_ADC_PRIORITY              ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 0))

// External interrupt priority for the user button
#define IRQ_EXTI15_10_PRIORITY        ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 0))

// I2C event and timer interrupt priorities for Sensirion sensor operations.
#define IRQ_I2C1_EV_PRIORITY          ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 1))
#define IRQ_TIM5_PRIORITY             ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 2))

// USART2 interrupt priority for Modbus operations.
#define IRQ_USART2_PRIORITY           ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 4))

// SPI1 interrupt priority for FRAM operations, critical for data storage/retrieval.
#define IRQ_SPI1_PRIORITY             ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 3))

// DMA stream priorities for SPI1, used for efficient data transfer with FRAM.
#define IRQ_DMA2_STREAM2_PRIORITY     ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 4))
#define IRQ_DMA2_STREAM3_PRIORITY     ((uint32_t) (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY + 4))


/**
 * @brief configures the priority levels for various types IRQs by setting up the priorities 
 * in NVIC.
 */

void irq_set_priorities(void);
#endif /* A08782D2_9225_495B_855C_DF94848E8FC6 */
