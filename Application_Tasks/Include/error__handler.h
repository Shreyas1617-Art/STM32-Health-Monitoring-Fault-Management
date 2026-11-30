#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

#define STARTUP_TASK_STACK_SIZE   (512)
#define STARTUP_TASK_PRIORITY     (configMAX_PRIORITIES - 1)


/***
 * The Startup task is 
 */

#define  ERROR_HANDLER_TASK_SIZE   (256)
#define  ERROR_HANDLER_TASK_PRIORITY (configMAX_PRIORITIES - 1)
#define  EVT_BLINK_NUMBER           (3)

#define EVT_DELAY_MILLISECOND      (100)


typedef enum
{
    SYSTEM_ANALOG_WATCHDOG_ERROR = 0,

    //Sensor Read Error
    EVT_SENSOR_READ_FAIL,

    //FRAM INTILIZATION EROR
    EVT_FRAM_INIT_FAIL,

    //Modbus Mutex Errors
    EVT_MODBUS_MUTEX_NOT_CREATED,

    EVT_MODBUS_MUTEX_TIMEOUT,

    //Modbus Middleware UART TX Error ID
    EVT_MODBUS_UART_TX_ERROR,

    EVT_MODBUS_SLAVE_WRITE_HOLDING_REGS_FAIL,
    EVT_MODBUS_SLAVE_WRITE_COIL_FAIL,
    EVT_MODBUS_SLAVE_CRC_MISMATCH,

    //mODBUS Internal Data uPDATE Errors
    EVT_MODBUS_DATA_UPDATE_COIL_FAIL,
    EVT_MODBUS_DATA_UPDATE_HOLDING_REGS_FAIL,

    //Total Number of Error Codes
    EVT_MAX



}event_id_e;



void error_handler_send_message(event_id_e error);


void error_handler_send_message_from_isr(event_id_e error);

void error_handler_task_start();

void error_handler_led_blink(void);


#endif /* ERROR_HANDLER_H */
