/**
 * @brief provides enumeration and function prototypes for intialising and configuring EXTI.
 */
#ifndef PERIPHERALS_EXTI_H
#define PERIPHERALS_EXTI_H

#include "gpio.h"

/**
 *@brief GPIO Ports that can be used as the source for external interrupts
 */

typedef enum
{
    GPIO_PORT_A = 0,
    GPIO_PORT_B,
    GPIO_PORT_C,
    GPIO_PORT_D,
    GPIO_PORT_E,
    GPIO_PORT_F,
    GPIO_PORT_G,
    GPIO_PORT_H
} exti_gpio_port_e;


/**
  * @brief specific lines that can trigger the external interrupt
*/
typedef enum
{
    EXTI_PIN_0 = 0,
    EXTI_PIN_1,
    EXTI_PIN_2,
    EXTI_PIN_3,
    EXTI_PIN_4,
    EXTI_PIN_5,
    EXTI_PIN_6,
    EXTI_PIN_7,
    EXTI_PIN_8,
    EXTI_PIN_9,
    EXTI_PIN_10,
    EXTI_PIN_11,
    EXTI_PIN_12,
    EXTI_PIN_13,
    EXTI_PIN_14,
    EXTI_PIN_15,
    EXTI_VOLATGE_DETECTION,
    EXTI_RTC_ALARM,
    EXTI_USB_OTG_FS,
    EXTI_DONT_USE,
    EXTI_RTC_TEMPER,
    EXTI_RTC_WAKEUP
} exti_source_e;

/**
 * @brief define the edge sensitivity for external interrupt triggers
 */

typedef enum
{
    EXTI_TRIGGER_NONE = 0,
    EXTI_TRIGGER_RISING,
    EXTI_TRIGGER_FALLING,
    EXTI_TRIGGER_RISING_FALLING
} exti_trigger_e;

void exti_set_source(exti_gpio_port_e port , exti_source_e pin );
void exti_set_trigger_edge(exti_source_e pin , exti_trigger_e trigger);
void exti_enable_irq(exti_source_e source, IRQn_Type irq_num);
void exti_disable_irq(exti_source_e source , IRQn_Type irq_num);

#endif /* PERIPHERALS_EXTI_H */
