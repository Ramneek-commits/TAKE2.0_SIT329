#ifndef GPIO_DEAKIN_H
#define GPIO_DEAKIN_H

#include <Arduino.h>

/*
 * GPIO Port definitions
 *
 * PORT_A = SAMD21 Port A
 * PORT_B = SAMD21 Port B
 */
enum GPIO_Port
{
    PORT_A = 0,
    PORT_B = 1
};

/*
 * GPIO direction modes
 */
enum GPIO_Mode
{
    GPIO_INPUT = 0,
    GPIO_OUTPUT = 1
};

/*
 * GPIO logical states
 */
enum GPIO_State
{
    GPIO_LOW = 0,
    GPIO_HIGH = 1
};


/*
 * Custom GPIO class for the SAMD21.
 *
 * This class replaces the basic functionality of:
 *
 * pinMode()
 * digitalWrite()
 * digitalRead()
 *
 * using direct SAMD21 GPIO register access.
 */
class GPIO_DEAKIN
{
public:

    /*
     * Configure a GPIO pin as INPUT or OUTPUT.
     *
     * Returns true when successful.
     */
    bool Config_GPIO(GPIO_Port PortNum,
                     uint8_t PinNum,
                     GPIO_Mode Mode);


    /*
     * Write HIGH or LOW to a GPIO pin.
     *
     * Returns true when successful.
     */
    bool Write_GPIO(GPIO_Port PortNum,
                    uint8_t PinNum,
                    GPIO_State State);


    /*
     * Read the current state of a GPIO pin.
     *
     * Returns GPIO_HIGH or GPIO_LOW.
     */
    GPIO_State Read_GPIO(GPIO_Port PortNum,
                         uint8_t PinNum);
};

#endif