#ifndef TASK_H
#define TASK_H

#include "FreeRTOSConfig.h"
#include "../RTOS/FreeRTOS/Source/include/FreeRTOS.h"
#include "../RTOS/FreeRTOS/Source/include/task.h"

/**
 * @file task.h
 * @brief Startup task configuration for application initialization.
 * @author Shreyas Poojary
 */

#define STARTUP_TASK_STACK_SIZE  (512U)
#define STARTUP_TASK_PRIORITY    (configMAX_PRIORITIES -1)

#define SENSOR_STACK_SIZE        (512U)
#define SENSOR_TASK_PRIORITY     (configMAX_PRIORITIES - 3)

#define MODBUS_STACK_SIZE        (512)
#define MODBUS_TASK_PRIORITY     (configMAX_PRIORITIES -5)

#define MODBUS_DATA_PRIO_STACK_SIZE        (512)
#define MODBUS_DATA_PRIO_TASK_PRIORITY     (configMAX_PRIORITIES -6)



#endif /* TASK_H */
