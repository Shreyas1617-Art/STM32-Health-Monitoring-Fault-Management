#ifndef CD48D649_62B0_4892_BF2F_D0521593A2C4
#define CD48D649_62B0_4892_BF2F_D0521593A2C4
#include "error.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdint.h"


typedef struct 
{
   uint16_t index;
   uint16_t amb_temp;
   uint16_t temp;
}sensor_task_data_t;

/**
 * sensor task and message id and enumeration
 */
typedef enum 
{
    SAMPLING_INTERVAL_UPDATE,

}sampling_msg_t;

typedef struct 
{
   sampling_msg_t msg_id;
   uint16_t sampling_event;
}sensor_msg_t;

/**
 * @brief enqueue msg to the Sensor task
 * @package msg_id
 * @param sampling interval
 * @return error_msg
 * ERR FAIL MEANS QUEUE is full
 */
error_t sensors_task_send_msg(sensors_msg_e msg_id, uint16_t sampling_interval);

void sensors_task_start(void);




#endif /* CD48D649_62B0_4892_BF2F_D0521593A2C4 */
