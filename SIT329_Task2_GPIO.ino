#include "GPIO_DEAKIN.h"


/*
 * Create an object from our custom GPIO class.
 */
GPIO_DEAKIN gpio;


/*
 * Arduino Nano 33 IoT built-in LED:
 *
 * Board label = D13
 * SAMD21 MCU pin = PA17
 *
 * Therefore:
 *
 * Port = A
 * Pin  = 17
 */
const GPIO_Port LED_PORT = PORT_A;
const uint8_t LED_PIN = 17;



void setup()
{
    /*
     * Configure PA17 as an OUTPUT using
     * our own Config_GPIO() method.
     *
     * We do NOT use pinMode().
     */
    gpio.Config_GPIO(
        LED_PORT,
        LED_PIN,
        GPIO_OUTPUT
    );
}



void loop()
{
    /*
     * Drive PA17 HIGH.
     *
     * This uses our own Write_GPIO()
     * instead of digitalWrite().
     */
    gpio.Write_GPIO(
        LED_PORT,
        LED_PIN,
        GPIO_HIGH
    );


    /*
     * Keep LED ON for 1 second.
     */
    delay(1000);


    /*
     * Drive PA17 LOW.
     */
    gpio.Write_GPIO(
        LED_PORT,
        LED_PIN,
        GPIO_LOW
    );


    /*
     * Keep LED OFF for 1 second.
     */
    delay(1000);
}