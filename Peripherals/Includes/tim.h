/**
 * @brief includes function prototypes and macros used in code to access the timer used in application
 */
#ifndef C194C5F2_04BA_49A4_B6EA_52F790B434A1
#define C194C5F2_04BA_49A4_B6EA_52F790B434A1

#include "mcu.h"

/**
 * @brief Configures TIM2 to generate periodic ADC trigger events.
 */
void tim2_init(void);

/**
 * @brief Initializes TIM5 for timing required by Sensirion sensor operations.
 */
void timer5_init(void);

#endif /* C194C5F2_04BA_49A4_B6EA_52F790B434A1 */
