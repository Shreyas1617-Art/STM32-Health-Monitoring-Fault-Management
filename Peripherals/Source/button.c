/**
 * @brief Button initialization and EXTI interrupt handling.
 */
#include "button.h"
#include "exti.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "rcc.h"

/**
 * @brief semaphore for its synchornised button press with is EXTI
 */
static SemaphoreHandle_t exti15_10_semaphore_handle = NULL;

void button_init(void)
{
    // Create a semaphore for EXTI
    exti15_10_semaphore_handle = xSemaphoreCreateBinary();

    configASSERT(exti15_10_semaphore_handle != NULL);

    exti_set_source(GPIO_PORT_C, EXTI_PIN_13);
    exti_set_trigger_edge(EXTI_PIN_13, EXTI_TRIGGER_FALLING);
    EXTI->PR = EXTI_PR_PR13;
    exti_enable_irq(EXTI_PIN_13, EXTI15_10_IRQn);
}

void button_check_and_Ack_iwdg_evt(void)
{
    //Check for IWDG repeat and handle with ack

    if(rcc_iwdg_flag_active())
    {
        if (button_wait_for_ack(BUTTON_ACK_BLINK_INTERVAL))
        {
            rcc_clear_reset_flags();
            gpio_toggle_pin(USER_LED_PORT, USER_LED_PIN);
        }
    }
}

bool button_wait_for_ack(uint32_t timeout_ms)
{
    if (exti15_10_semaphore_handle == NULL)
    {
        return false;
    }

    return xSemaphoreTake(exti15_10_semaphore_handle,
                          pdMS_TO_TICKS(timeout_ms)) == pdTRUE;
}

void EXTI15_10_IRQHandler(void)
{
    BaseType_t higher_priority_task_woken = pdFALSE;

    if ((EXTI->PR & EXTI_PR_PR13) != 0U)
    {
        EXTI->PR = EXTI_PR_PR13;

        if ((USER_BUTTON_PORT->IDR & (1UL << USER_BUTTON_PIN)) == 0U &&
            exti15_10_semaphore_handle != NULL)
        {
            (void)xSemaphoreGiveFromISR(exti15_10_semaphore_handle,
                                        &higher_priority_task_woken);
        }
    }
    portYIELD_FROM_ISR(higher_priority_task_woken);
}