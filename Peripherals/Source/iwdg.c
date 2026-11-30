/**
 * @brief Configures and starts the independent watchdog with the configured timeout.
 */
#include "iwdg.h"
#include "rcc.h"

/***
 * @brief
 * @param timeout
 * @param pre_scalar
 */
static void iwdg_Config(uint16_t timeout, iwdg_prescalar pre_scalar)
{
    uint32_t calculated_val;
    uint32_t prescalar_val;
    uint32_t max_timeout;

    switch (pre_scalar)
    {
        case IWDG_PRECALAR_4:
            prescalar_val = 4UL;
            max_timeout = 512UL;
            break;
        case IWDG_PRECALAR_8:
            prescalar_val = 8UL;
            max_timeout = 1024UL;
            break;
        case IWDG_PRECALAR_16:
            prescalar_val = 16UL;
            max_timeout = 2048UL;
            break;
        case IWDG_PRECALAR_32:
            prescalar_val = 32UL;
            max_timeout = 4096UL;
            break;
        case IWDG_PRECALAR_64:
            prescalar_val = 64UL;
            max_timeout = 8192UL;
            break;
        case IWDG_PRECALAR_128:
            prescalar_val = 128UL;
            max_timeout = 16384UL;
            break;
        case IWDG_PRECALAR_256:
            prescalar_val = 256UL;
            max_timeout = 32768UL;
            break;
        default:
            return;
    }

    if ((uint32_t)timeout > max_timeout)
    {
        timeout = (uint16_t)max_timeout;
    }

    calculated_val =
        (((uint32_t)timeout * RCC_LSI_FREQ) / (prescalar_val * 1000UL));
    if (calculated_val > 0UL)
    {
        calculated_val--;
    }

    IWDG->PR = (uint32_t)pre_scalar;
    IWDG->RLR = calculated_val;

    while ((IWDG->SR & (IWDG_SR_PVU | IWDG_SR_RVU)) != 0UL)
    {
    }

    iwdg_reset();
}

void iwdg_init(void)
{
    /* Enable the LSI clock used by the independent watchdog. */
    rcc_lsi_enable();

    /* Unlock the IWDG prescaler and reload registers. */
    iwdg_enable_write_access();

    iwdg_Config(IWDG_TIMEOUT, IWDG_PRECALAR_32);

    /* Start the watchdog after its settings are ready. */
    watchdog_enable();
}

