#include "queue.h"
#include "error__handler.h"
#include "gpio.h"

static QueueHandle_t error_handler_queue_handle = NULL;

static uint32_t error_count[EVT_MAX] = {0};




/**
 * Track ative state of LED Blinking
 */
static bool is_blinking_active = false;


void error_handler_led_blink(void)
{
    for (uint32_t blink = 0U; blink < EVT_BLINK_NUMBER; blink++)
    {
        gpio_toggle_pin(USER_LED_PORT, USER_LED_PIN);
        vTaskDelay(pdMS_TO_TICKS(EVT_DELAY_MILLISECOND));
        gpio_toggle_pin(USER_LED_PORT, USER_LED_PIN);
        vTaskDelay(pdMS_TO_TICKS(EVT_DELAY_MILLISECOND));
    }

    gpio_write_pin(USER_LED_PORT, USER_LED_PIN, GPIO_PIN_RESET);
}

static void error_handler_task(void *param)
{
    event_id_e received_error;
    (void)param;
    
    while(1)
    {
        if (xQueueReceive(error_handler_queue_handle, &received_error, portMAX_DELAY) == pdPASS)
        {
            if ((received_error >= SYSTEM_ANALOG_WATCHDOG_ERROR) &&
                (received_error < EVT_MAX))
            {
                error_count[received_error]++;
            }

            switch(received_error)
            {
                case SYSTEM_ANALOG_WATCHDOG_ERROR:
                case EVT_SENSOR_READ_FAIL:
                case EVT_FRAM_INIT_FAIL:
                case EVT_MODBUS_MUTEX_NOT_CREATED:
                case EVT_MODBUS_MUTEX_TIMEOUT:
                case EVT_MODBUS_UART_TX_ERROR:
                case EVT_MODBUS_SLAVE_WRITE_HOLDING_REGS_FAIL:
                case EVT_MODBUS_SLAVE_WRITE_COIL_FAIL:
                case EVT_MODBUS_SLAVE_CRC_MISMATCH:
                case EVT_MODBUS_DATA_UPDATE_COIL_FAIL:
                case EVT_MODBUS_DATA_UPDATE_HOLDING_REGS_FAIL:
                    error_handler_led_blink();
                    break;

                case EVT_MAX:
                default:
                    break;
            }
        }
    }
}

void error_handler_task_start()
{
    error_handler_queue_handle =  xQueueCreate((UBaseType_t)10 , sizeof(event_id_e));

    //if queue creation failed , handle as needed , maybe halt the system  here!

    if(error_handler_queue_handle == NULL)
    {
        while(1);
    }

    configASSERT(pdPASS == xTaskCreate(
        error_handler_task,
        "error_handler_task",
        ERROR_HANDLER_TASK_SIZE,
        NULL,
        ERROR_HANDLER_TASK_PRIORITY,
        NULL));
}

void error_handler_send_message(event_id_e error)
{
    if (error_handler_queue_handle != NULL)
    {
        (void)xQueueSend(error_handler_queue_handle, &error, portMAX_DELAY);
    }
}


void error_handler_send_message_from_isr(event_id_e error)
{
    BaseType_t higher_priority_task_woken = pdFALSE;

    if (error_handler_queue_handle != NULL)
    {
        (void)xQueueSendFromISR(error_handler_queue_handle, &error, &higher_priority_task_woken);
    }
    
    portYIELD_FROM_ISR(higher_priority_task_woken);
}