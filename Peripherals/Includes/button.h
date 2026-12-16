#ifndef AAEDE8D2_B778_465D_A24F_2F308A85F828
#define AAEDE8D2_B778_465D_A24F_2F308A85F828

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief MS for button for wait during blinking
 */
#define BUTTON_ACK_BLINK_INTERVAL  ((uint32_t)500)
#define IRQ_ADC_PRIORITY configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY

/**
 * sets up the semaphore and configures external interrupts for the nucleo board USER button
 */
void button_init(void);

/**
 * Handles an reset of  IWDG  rest event,It checks for the event , requires user ack through button
 * press and clears IWG flags
 */
void button_check_and_Ack_iwdg_evt(void);

bool button_wait_for_ack(uint32_t timeout_ms);

void EXTI15_10_IRQHandler(void);
#endif /* AAEDE8D2_B778_465D_A24F_2F308A85F828 */

