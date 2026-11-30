#include "flash.h"

void flash_memory_wait_states(uint8_t clk)
{
    uint32_t latency;

    FLASH->ACR &= ~(FLASH_ACR_LATENCY | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN |FLASH_ACR_DCEN
                     | FLASH_ACR_ICRST | FLASH_ACR_DCRST);

    //set the bits
    FLASH->ACR |= ~(FLASH_ACR_DCEN |FLASH_ACR_ICRST | FLASH_ACR_DCRST );

    //configure clock latency based on the clk inout
    latency = (clk - 1U) / 30U;
    //set the  Flash memory latency based  on the calculated latency
    FLASH->ACR |= (latency << FLASH_ACR_LATENCY_Pos);


}