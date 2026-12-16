#ifndef FB2EA932_9EB6_4F9E_8A8E_4F9C8FA05E66
#define FB2EA932_9EB6_4F9E_8A8E_4F9C8FA05E66

#include "../../Project_Include/mcu.h"
#include "gpio.h"


#define USER_LED_PORT    GPIOA
#define USER_LED_PIN     GPIO_PIN_5
#define USER_BUTTON_PORT GPIOC
#define USER_BUTTON_PIN  GPIO_PIN_13

#define TEST_PIN         GPIOC
#define TEST_PORT        GPIO_PIN_7

//Sensirion sensors
#define SENSIRION_SCL_PORT   GPIOB
#define SENSIRION_SCL_PIN    GPIO_PIN_8
#define SENSIRION_SDA_PORT   GPIOB
#define SENSIRION_SDA_PIN    GPIO_PIN_9

//Modbus Comunication

// Modbus Communication Interface
#define MODBUS_TX_PORT      GPIOA
#define MODBUS_TX_PIN       GPIO_PIN_2
#define MODBUS_RX_PORT      GPIOA
#define MODBUS_RX_PIN       GPIO_PIN_3

// FRAM (External Memory) Interface
#define FRAM_SCK_PORT       GPIOB
#define FRAM_SCK_PIN        GPIO_PIN_3
#define FRAM_MISO_PORT      GPIOB
#define FRAM_MISO_PIN       GPIO_PIN_4
#define FRAM_MOSI_PORT      GPIOB
#define FRAM_MOSI_PIN       GPIO_PIN_5
#define FRAM_CS_PORT        GPIOA
#define FRAM_CS_PIN         GPIO_PIN_10

#endif /* FB2EA932_9EB6_4F9E_8A8E_4F9C8FA05E66 */
