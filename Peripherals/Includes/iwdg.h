/**
 * @brief this file includes intialisation and macros related to independent watch dog
 */
#ifndef BFF2D935_A0A7_44FA_8B99_F970B221418C
#define BFF2D935_A0A7_44FA_8B99_F970B221418C

#include "mcu.h"

/**
 * @brief IWDG definations
 */
#define  IWDG_KEY_ENABLE      (0x0000CCCC)
#define  IWDG_REGISTER_ACCESS (0x00005555)
#define  IWDG_RELOAD_KEY      (0x0000AAAA)

/**
 * @brief Watchdog timeout in milliseconds.
 */
#define IWDG_TIMEOUT          ((uint16_t)4000)

/**
 * @brief Enumeration for the IWDG presacalrs
 */

typedef enum
{
    IWDG_PRECALAR_4   = 0x00,
    IWDG_PRECALAR_8   = 0x01,
    IWDG_PRECALAR_16  = 0x02,
    IWDG_PRECALAR_32  = 0x03,
    IWDG_PRECALAR_64  = 0x04,
    IWDG_PRECALAR_128 = 0x05,
    IWDG_PRECALAR_256 = 0x06,

}iwdg_prescalar;

/**
 * @brief starts the watchdog
 */
static inline void watchdog_enable(void)
{
    IWDG->KR = IWDG_KEY_ENABLE;
}

/**
 * @brief enables the access to the IWDG registers
 */
static inline void iwdg_enable_write_access(void)
{
    IWDG->KR = IWDG_REGISTER_ACCESS;
}

/**
 * @brief
 */

static inline void iwdg_reset(void)
{
    IWDG->KR = IWDG_RELOAD_KEY;
}

/**
 * @brief Initializes IWDG with IWDG_TIMEOUT.
 */
void iwdg_init(void);

#endif /* BFF2D935_A0A7_44FA_8B99_F970B221418C */
