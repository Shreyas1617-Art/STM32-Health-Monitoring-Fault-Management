#include "mcu.h"
#include "system_health.h"
#include "error__handler.h"
#include "gpio.h"
#include "tim.h"
#include "adc.h"
#include "iwdg.h"


//Todo: //include iwdg.h


/**
 * global health variable
 */
volatile bool  g_sensor_task_ok = false;


//MCU temp flag
static volatile bool mcu_temp_ok = true;

//Variable to update the recieved temp value from ADC

static volatile uint8_t ADC1_CONVERSION_COMPLETE = 0;
static volatile uint16_t ADC1_TEMP_VAL = 0;


//Optional flag and variable used for demonstrating  obtaining the updated MCU temperature
static volatile LOG_SIGNAL ADC1_CONVERSION_COMPLETE = 0;
static volatile uint16_t adc_temp_val               = 0;

//Todo :    define temperature_to_Adc() conversion funtion

static uint16_t temperature_to_adc(float temP)
{
  const float AVERAGE_SLOPE_VALUE  = 0.0025;
  const float VOLTAGE_AT_25_CELSIUS = 0.25;
  const float VREF = 3.3F;

  //calculate the sensor voltage for the given temperature(See Ref MANUAL Page no 376)
  float voltage  =  ((temP - 25) *  AVERAGE_SLOPE_VALUE)+VOLTAGE_AT_25_CELSIUS;

  //Conver the temp value to ADC value
  //formula : 
  uint16_t adc_val =  (voltage / VREF)*4095;

  return adc_val;

}

/***
 * @brief computes the temperature value from the sensor
 * @param adc_val temperature value from adc to temp conversion
 * @param parameter passed to the the task
 */
static float adc_to_temperature(uint16_t adc_Val)
{
  const float AVERAGE_SLOPE_VALUE  = 0.0025;
  const float VOLTAGE_AT_25_CELSIUS = 0.25;
  const float VREF = 3.3F;

  float adc = (adc_Val/4095)*VREF;

  float temp = ((adc - VOLTAGE_AT_25_CELSIUS)/AVERAGE_SLOPE_VALUE)+25U;

  return temp;
}



/**
 * @brief system health Monitor task to keep track of MCU health in case of MCU failure or 
 * Malfunction lets trigger the Watchdog periodically
 * @param param parameter passed to the task
 * 
 */

static void sys_health_monitor_task(void *param)
{
  float internal_temp;

  // Todo: Convert the temperature high/low thresholds to ADC values using temperature_to_adc()

  uint16_t tempeprature = temperature_to_adc(ADC1_TEMP_CELSIUS_HIGH);
  uint16_t temp_low = temperature_to_adc(ADC1_TEMP_CELSIUS_LOW);

  awd_init(ADC1 , ADC_CH18 , tempeprature , temp_low );



  // Todo: Initialize the analog watchdog using thresholds converted to ADC counts.

  // Initialize the IWDG here if not in Debug Mode
  //if ((CoreDebug->DHCSR & CoreDebug_DHCSR_C_DEBUGEN_Msk) == 0)
  //{
    // Debugger not connected, safe to enable IWDG
    // Todo: call iwdg_init()
 // }

 / Variable used to check the system health
  bool system_healthy;

 if(system_healthy)
 {
    iwdg_init();
    g_sensor_task_ok = false;
 }

  

  // Specify the frequency of task execution and,
  // Initialize the xLasatWakeTime variable with the current time
  const TickType_t xFrequency = pdMS_TO_TICKS(1000);
  TickType_t xLastWakeTime = xTaskGetTickCount();

  while (1)
  {
    // Wait for the next cycle
    xTaskDelayUntil(&xLastWakeTime, xFrequency);

    // Todo remove later
    //gpio_toggle_pin(USER_LED_PORT, USER_LED_PIN);



    // Optional: Get the temperature for demonstration purposes
    if (ADC1_CONVERSION_COMPLETE)
    {
      internal_temp= adc_to_temperature(adc_temp_val);
      ADC1_CONVERSION_COMPLETE = 0;
    }

    // Check if all critical tasks are running correctly
    system_healthy = g_sensor_task_ok && mcu_temp_ok;

    if (system_healthy)
    {
      // Todo: call iwdg_reset()

      g_sensor_task_ok = false;
      // ... reset any other task flags as well
    }
    else
    {
      // Handle the system health issue (e.g., log error to FRAM, take corrective action)
    }

    // Get rid of unused variable warning
    (void)internal_temp;
  }
}

void sys_health_monitor_task_start(void)
{
  // Setup for getting MCU temperature (TIM2 and ADC)
  tim2_init();
  adc_init();

  configASSERT(xTaskCreate(sys_health_monitor_task,
                           "System Health Monitor Task",
                           SYS_HEALTH_MONITOR_STACK_SIZE,
                           NULL,
                           SYS_HEALTH_MONITOR_TASK_PRIORITY,
                           NULL) == pdPASS);
}

// Todo: Define ADC_IRQHandler()
/**
 * @brief interrupt service routine
 * Handles th ADC  watchdog alerts  , EOC flag setting , overrun flag clearing
 */

void ADC_IRQHandler()
{
  if(ADC1->SR & ADC_SR_AWD)
  {
     //clear adc analog watchdog flag
     ADC1->SR &= ~(ADC_SR_AWD);

     //Alert the error handler due to 
     error_handler_send_message_from_isr(SYSTEM_ANALOG_WATCHDOG_ERROR);

     mcu_temp_ok = false; 
  }

  //check if the conversion flag is set

  if(ADC1->SR & ADC_SR_EOC)
  {
    gpio_toggle_pin(USER_LED_PORT, USER_LED_PIN);

    adc_temp_val =    ADC1->DR;

    //set the conversion complete the flag
    ADC1_CONVERSION_COMPLETE = 1;

    //clear the eoc FlagStatus

    ADC1->SR &= ~ADC_SR_EOC;

  }

  //check if the overrun flag is SET USING ADC_SR_OVR macro
  if(ADC1->SR & ADC_SR_OVR)
  {
    //Clear the overrun flag
    ADC1->SR &= ~(ADC_SR_OVR);
  }
}













































