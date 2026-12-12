/***
 * @file mcu.c
 * @brief STM32F446 MCU configuration for the low-latency trade simulator.
 * @author Shreyas Poojary
 */

/* Includes */
#include <stdint.h>
#include "mcu.h"
#include "task.h"
#include "rcc.h"
#include "gpio.h"
#include "gpio_def.h"
#include "error__handler.h"
#include "system_health.h"
#include "sensor.h"
#include "interrupt.h"
#include "interrupt.h"
#include "modbus_slave.h"
#include "system_events.h"

EventGroupHandle_t event_group;

/* Static function declarations */
static void startup(void);
static void startup_task(void *parameters);

/**
 * @brief Creates the application startup task.
 * @return None
 */
static void startup(void)
{
    configASSERT(pdPASS == xTaskCreate(
        startup_task,
        "Startup_task",
        STARTUP_TASK_STACK_SIZE,
        NULL,
        STARTUP_TASK_PRIORITY,
        NULL));
}

int main(void)
{
  /* Initial RCC configuration and clock frequency tests */
  uint32_t system_clock = 0;
  uint32_t hclk         = 0;
  uint32_t apb1_clock   = 0;
  uint32_t apb2_clock   = 0;

  rcc_init();

  system_clock = rcc_get_sysclk_freq();
  hclk         = rcc_get_hclk_freq();
  apb1_clock   = rcc_get_pclk1_freq();
  apb2_clock   = rcc_get_pclk2_freq();

  (void)system_clock;
  (void)hclk;
  (void)apb1_clock;
  (void)apb2_clock;

  // Update the 'SystemCoreClock' variable required by FreeRTOS
  SystemCoreClockUpdate();

  // Initialize the required GPIOs
  gpio_init();

  // Set IRQ priorities
  irq_set_priorities();

  // Create the startup task
  startup();

  //DMA
  dma_init();

  //fram
  fram_init();

  

  // Start the FreeRTOS scheduler
  vTaskStartScheduler();

  while (1)
  {

  }
}

/**
 * Startup task used for the required FreeRTOS initializations on startup.
 */
static void startup_task(void *param)
{
  // Initialize the USER button
  button_init();

  // Check if the IWDG caused a reset
  button_check_and_acknowledge_iwdg_event();

  // Start the Error Handler Task
  error_handler_task_start();

  // Start the Sensors Task
  sensors_task_start();

  // Start the System Health Monitor Task
  sys_health_monitor_task_start();

  //Start Modbus Task
  modbus_slave_tasks_start();

  //system event update
  system_event_group = xEventGroupCreate();
  configASSERT(system_event_group != NULL);

  // Delete the startup task
  vTaskDelete(NULL);  
}

/**
 * Creates the startup task.
 */
static void startup(void)
{
  configASSERT(pdPASS == xTaskCreate(startup_task, "Startup Task", STARTUP_TASK_STACK_SIZE, NULL, STARTUP_TASK_PRIORITY, NULL));
}






























