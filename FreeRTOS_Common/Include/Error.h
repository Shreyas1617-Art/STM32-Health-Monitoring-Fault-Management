#ifndef ERROR_H
#define ERROR_H
#include <stdio.h>

typedef enum
{
    RRR_OK,
    RRR_FAIL,
    RRR_TIMEOUT,
    RRR_INVALID_PARAM
} error_t;

void error_handler_send_msg_from_isr(error_t error);

#endif /* ERROR_H */
