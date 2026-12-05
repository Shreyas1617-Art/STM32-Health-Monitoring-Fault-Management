/**
 * @brief
 */
#include "mcu.h"

#include "tim.h"
#include "rcc.h"
#include "rcc_clock_defs.h"

#define TIM2_TRIGGER_FREQUENCY_HZ (1UL)
#define TIM2_TRIGGER_TICKS        (10000UL)

void tim2_init(void)
{

    //Timer frequency equal APB1 TIM2 CLOCK FREQUENCY /(1 + PRE SCALAR ) = 90MHZ /(1 + 8999) =  10KHZ
    //Trigger frequency would be scale down frequency  10K/(1+ ARR) = 10K/(1+ 9999) - 1 HZ
    //ARR IS Auto reload register.

    uint32_t timer_clock_hz = rcc_get_pclk1_freq();
    uint32_t prescaler;

    

    if (RCC_GET_PCLK1_DIV() != RCC_CFGR_PPRE1_DIV1)
    {
        timer_clock_hz *= 2UL;
    }

    //prescaler = (timer_clock_hz /
      //           (TIM2_TRIGGER_FREQUENCY_HZ * TIM2_TRIGGER_TICKS)) - 1UL;

    //enable the clock for the TIM2
    RCC_TIM2_CLK_ENABLE();

    TIM2->CR1 = 0UL;
    TIM2->CR2 |= TIM_CR2_MMS_1;

    TIM2->PSC = 8999;
    TIM2->ARR = TIM2_TRIGGER_TICKS - 1UL;

    // set the MMS  bits to  "Update" mode
    TIM2->CNT = 0UL;
    
    //set the UG bit to generate an Event
    TIM2->EGR |= TIM_EGR_UG;
    TIM2->CR1 = TIM_CR1_CEN;
}

/**
 * @brief 
 */
void timer5_init(void)
{

    //ALWAYS ENABLE THE CLK IF YOU WANT TO trigeer any ports
    RCC_TIM5_CLK_ENABLE();

    //Timer 5 Setup
    TIM5->CR1 &= ~(TIM_CR1_CEN);
    TIM5->SR = 0;
    TIM5->CNT = 0;

    //Set the Pre Scalar 1MHZ  Frequency
    TIM5->PSC = 89;

    //Force an Update event to apply prescalar immediately
    TIM5->SR &=  ~(TIM_SR_UIF);
    
    //One Pulse mode
    TIM5->CR1  |= (TIM_CR1_OPM);

    //We enable the Timer 5 interrupt in NVIC 
    NVIC_EnableIRQ(TIM5_IRQn);

}

/**
 * @brief
 */
void timer5_delay_msec(uint32_t microsecond)
{
    //Disbale the counter to ensure proper configuration
    TIM5->CR1 &= ~(TIM_CR1_CEN);

    //Set the Microsecond for the desired delay
    TIM5->ARR = microsecond -1;

    //Clear counter and update flag
    TIM5->CNT = 0;
    TIM5->CNT &= ~(TIM_SR_UIF);

    //Enable and update inteerupts
    TIM5->DIER |= (TIM_DIER_UIE);

    //Enable the counter
    TIM5->CR1 |= (TIM_CR1_CEN);

}