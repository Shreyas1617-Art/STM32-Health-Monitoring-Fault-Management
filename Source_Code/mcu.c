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
#include "interrupt.h"
#include "interrupt.h"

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

/**
 * @brief Initializes application services after the scheduler starts.
 * @param parameters Pointer to task parameters. This is currently unused.
 * @return None
 */
static void startup_task(void *parameters)
{
    (void)parameters;

    error_handler_task_start();

    sys_health_monitor_task_start();
    //Test the the error handler
    // for(event_id_e error = 0; error<EVT_MAX;error++)
    // {
    //     error_handler_send_message(error);
    //     vTaskDelay(pdMS_TO_TICKS(1000));
    // }
    // vTaskDelete(NULL);
}

/**
 * @brief Application entry point.
 * @return This function does not return during normal operation.
 */
int main(void)
{
    /*intial rcc tests configration*/
    uint32_t sysclk = 0;
    uint32_t hclk = 0;
    uint32_t apb1 = 0;
    uint32_t apb2 = 0;
    rcc_init();

    sysclk = rcc_get_sysclk_freq();
    hclk = rcc_get_hclk_freq();
    apb1 = rcc_get_pclk1_freq();
    apb2 = rcc_get_pclk2_freq();

    (void)sysclk;
    (void)hclk; 
     (void)apb1;
    (void)apb2;

    //enable the clock
    SystemCoreClockUpdate();

    //enable the gpio
    gpio_init();
    // set  irq priorities
    irq_set_priorities();

    sys_health_monitor_task();


    //create the task
    startup();
    //FreeRTOS TASK Schedular start
    vTaskStartScheduler();

    while (1)
    {
    }
}

static void startup_lopp(void *param)
{
    for(; ; )
    {
        //USER LED PORT
        gpio_toggle_pin(USER_LED_PORT ,USER_LED_PIN );
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}