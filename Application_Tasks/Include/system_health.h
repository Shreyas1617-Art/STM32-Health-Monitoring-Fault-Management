#ifndef F1C1EA11_D5C6_469D_9F26_49E870CB034F
#define F1C1EA11_D5C6_469D_9F26_49E870CB034F

#include <stdbool.h>
#include "FreeRTOS.h"
#include <stdint.h>


typedef uint8_t MY_LOG_SIGNAL;

#define LOG_SIGNAL MY_LOG_SIGNAL

/**
 * @brief Temperature threshold for the given ecu
 */

#define ADC1_TEMP_CELSIUS_HIGH  80
#define ADC1_TEMP_CELSIUS_LOW   -20

extern volatile bool  g_sensor_task_ok;

/**
 * @brief starts the system health task
 */
void sys_health_monitor_task_start(void);

/**
 * @brief the STACK will carry system health task which required to monitor MCU health
 */

#define SYS_HEALTH_MONITOR_STACK_SIZE   (256)
#define SYS_HEALTH_MONITOR_TASK_PRIORITY (configMAX_PRIORITIES -3)



#endif /* F1C1EA11_D5C6_469D_9F26_49E870CB034F */
