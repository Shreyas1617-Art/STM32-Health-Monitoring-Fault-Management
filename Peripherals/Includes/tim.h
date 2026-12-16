/**
 * @brief includes function prototypes and macros used in code to access the timer used in application
 */
#ifndef C194C5F2_04BA_49A4_B6EA_52F790B434A1
#define C194C5F2_04BA_49A4_B6EA_52F790B434A1

#include "mcu.h"

void tim2_init(void);

/**
 * @brief this function intialises timer clock based on senosrian sensor request
 */
void timer5_init(void);

/**
 * @brief
 */
void timer5_delay_msec(uint32_t microsecond);


#endif /* C194C5F2_04BA_49A4_B6EA_52F790B434A1 */
