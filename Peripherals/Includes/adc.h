#ifndef A0F8A011_9D16_4937_8245_B4272D5FD1B1
#define A0F8A011_9D16_4937_8245_B4272D5FD1B1

#include "mcu.h"
#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    ADC_CH0 = 0,
    ADC_CH1,
    ADC_CH2,
    ADC_CH3,
    ADC_CH4,
    ADC_CH5,
    ADC_CH6,
    ADC_CH7,
    ADC_CH8,
    ADC_CH9,
    ADC_CH10,
    ADC_CH11,
    ADC_CH12,
    ADC_CH13,
    ADC_CH14,
    ADC_CH15,
    ADC_CH16,
    ADC_CH17,
    ADC_CH18
} adc_channel_e;

/**
 * Initializes ADC1 for regular conversions on the internal temperature sensor.
 */
void adc_init(void);

/**
 * Configures the analog watchdog for one ADC channel.
 *
 * Thresholds are raw 12-bit ADC counts. Returns false if the ADC, channel, or
 * threshold range is invalid.
 */
bool awd_init(ADC_TypeDef *adc,
              adc_channel_e channel,
              uint16_t low_threshold,
              uint16_t high_threshold);

#endif /* A0F8A011_9D16_4937_8245_B4272D5FD1B1 */
