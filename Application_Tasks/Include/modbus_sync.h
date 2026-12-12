/**
 * @brief this file enusre safe concurrent opertions for modbus
 */
#ifndef A599EC6F_00B5_4DB3_9078_6FBB8C986779
#define A599EC6F_00B5_4DB3_9078_6FBB8C986779

#include "Error.h"
#include "FreeRTOS.h"

/**
 * @brief MODBUS Mutex timeout in ms
 */
#define MODBUS_MUTEX_TIMEOUT_MS     100
#define MODBUS_MUTEX_TIMEOUT_TICKS  pdMS_TO_TICKS(MODBUS_MUTEX_TIMEOUT_MS)

/**
 * @return ERR_OK
 */
error_t modbus_sync_create(void);

/**
 * Locks the semaphore to safely access Modbus data.
 * Waits for up to MODBUS_MUTEX_TIMEOUT_TICKS for the semaphore to become available.
 * @return ERR_OK if successful, MODBUS_MUTEX_TIMEOUT if timed out,
 *         or MODBUS_MUTEX_NOT_CREATED if the mutex was not created.
 */
error_t modbus_sync_lock(void);

/**
 * Unlocks the semaphore after accessing Modbus data.
 * @return ERR_OK if successful, MODBUS_MUTEX_UNLOCK_FAIL if unlocking fails,
 *         or MODBUS_MUTEX_NOT_CREATED if the mutex was not created.
 */
error_t modbus_sync_unlock(void);

#endif /* A599EC6F_00B5_4DB3_9078_6FBB8C986779 */
