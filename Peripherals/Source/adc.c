#include "adc.h"
#include "rcc_clock_defs.h"

#define ADC_MAX_CONVERSION_VALUE (0x0FFFU)

/**
 * Configures ADC1 to convert the internal temperature sensor when triggered
 * by TIM2_TRGO.
 */
static void adc1_config(void)
{
    ADC1->CR1 = ADC_CR1_EOCIE;
    ADC1->CR2 = ADC_CR2_EXTEN_0 |
                ADC_CR2_EXTSEL_1 |
                ADC_CR2_EXTSEL_2 |
                ADC_CR2_EOCS;

    /* Channel 18 requires the longest sample time for the temperature sensor. */
    ADC1->SMPR1 = (ADC1->SMPR1 & ~ADC_SMPR1_SMP18) | ADC_SMPR1_SMP18;

    /* Configure a one-conversion regular sequence on channel 18. */
    ADC1->SQR1 = 0U;
    ADC1->SQR3 = ((uint32_t)ADC_CH18 << ADC_SQR3_SQ1_Pos);

    /* Turn on ADC1 after its configuration is complete. */
    ADC1->CR2 |= ADC_CR2_ADON;
}

/**
 * Enables ADC1 and the internal temperature sensor, then configures ADC1.
 */
void adc_init(void)
{
    RCC_ADC1_CLK_ENABLE();

    /* Select the ADC clock prescaler (/4) and enable the temperature sensor. */
    ADC->CCR = (ADC->CCR & ~ADC_CCR_ADCPRE) |
               ADC_CCR_ADCPRE_0 |
               ADC_CCR_TSVREFE;

    adc1_config();
    NVIC_EnableIRQ(ADC_IRQn);
}

/**
 * Sets the analog watchdog thresholds and selects one regular channel.
 *
 * The watchdog interrupt is enabled on the shared ADC interrupt line.
 */
bool awd_init(ADC_TypeDef *adc,
              adc_channel_e channel,
              uint16_t low_threshold,
              uint16_t high_threshold)
{
    if (((adc != ADC1) && (adc != ADC2) && (adc != ADC3)) ||
        ((uint32_t)channel > (uint32_t)ADC_CH18) ||
        (low_threshold > high_threshold) ||
        (high_threshold > ADC_MAX_CONVERSION_VALUE))
    {
        return false;
    }

    adc->LTR = low_threshold;
    adc->HTR = high_threshold;

    adc->CR1 &= ~(ADC_CR1_AWDCH | ADC_CR1_AWDSGL |
                  ADC_CR1_AWDEN | ADC_CR1_AWDIE);
    adc->CR1 |= (((uint32_t)channel << ADC_CR1_AWDCH_Pos) & ADC_CR1_AWDCH) |
                ADC_CR1_AWDSGL |
                ADC_CR1_AWDEN |
                ADC_CR1_AWDIE;

    NVIC_EnableIRQ(ADC_IRQn);
    return true;
}
