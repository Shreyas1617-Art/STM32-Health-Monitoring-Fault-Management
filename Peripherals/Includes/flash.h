/**
 * @brief configurations for configuring flash memory of MCU
 */
#ifndef FLASH_H
#define FLASH_H
#include <stdint.h>
#include "../../Project_Include/mcu.h"

/**
 * @brief STM32F446 FLASH interface register layout.
 *
 * The device header defines the register fields and offsets in FLASH_TypeDef.
 */
typedef FLASH_TypeDef Flash_Interface_Register_TypeDef;

void flash_memory_wait_states(uint8_t clk);

#endif /* FLASH_H */
