#include "GPIO_DEAKIN.h"


// ----------------------------------------------------
// Config_GPIO()
// Configures a SAMD21 GPIO pin as INPUT or OUTPUT
// ----------------------------------------------------
bool GPIO_DEAKIN::Config_GPIO(GPIO_Port PortNum,
                              uint8_t PinNum,
                              GPIO_Mode Mode)
{
    // Check that Port A or Port B was selected
    if (PortNum != PORT_A && PortNum != PORT_B)
    {
        return false;
    }

    // GPIO pin number must be between 0 and 31
    if (PinNum > 31)
    {
        return false;
    }

    // Create a bit mask for the selected pin
    uint32_t PinMask = (1UL << PinNum);

    // Disable peripheral multiplexing.
    // This allows the PORT peripheral to control the pin as GPIO.
    PORT->Group[PortNum].PINCFG[PinNum].bit.PMUXEN = 0;


    // ---------------- OUTPUT ----------------
    if (Mode == GPIO_OUTPUT)
    {
        // DIRSET sets the direction bit to 1 = OUTPUT
        PORT->Group[PortNum].DIRSET.reg = PinMask;

        return true;
    }


    // ---------------- INPUT ----------------
    if (Mode == GPIO_INPUT)
    {
        // DIRCLR clears the direction bit = INPUT
        PORT->Group[PortNum].DIRCLR.reg = PinMask;

        // Enable the digital input buffer
        PORT->Group[PortNum].PINCFG[PinNum].bit.INEN = 1;

        return true;
    }


    return false;
}


// ----------------------------------------------------
// Write_GPIO()
// Writes HIGH or LOW to a selected GPIO pin
// ----------------------------------------------------
bool GPIO_DEAKIN::Write_GPIO(GPIO_Port PortNum,
                             uint8_t PinNum,
                             GPIO_State State)
{
    // Validate port
    if (PortNum != PORT_A && PortNum != PORT_B)
    {
        return false;
    }

    // Validate pin number
    if (PinNum > 31)
    {
        return false;
    }

    // Create bit mask
    uint32_t PinMask = (1UL << PinNum);


    // ---------------- HIGH ----------------
    if (State == GPIO_HIGH)
    {
        // OUTSET sets selected output pin HIGH
        PORT->Group[PortNum].OUTSET.reg = PinMask;

        return true;
    }


    // ---------------- LOW ----------------
    if (State == GPIO_LOW)
    {
        // OUTCLR sets selected output pin LOW
        PORT->Group[PortNum].OUTCLR.reg = PinMask;

        return true;
    }


    return false;
}


// ----------------------------------------------------
// Read_GPIO()
// Reads HIGH or LOW from a selected GPIO pin
// ----------------------------------------------------
GPIO_State GPIO_DEAKIN::Read_GPIO(GPIO_Port PortNum,
                                  uint8_t PinNum)
{
    // Invalid port
    if (PortNum != PORT_A && PortNum != PORT_B)
    {
        return GPIO_LOW;
    }

    // Invalid pin
    if (PinNum > 31)
    {
        return GPIO_LOW;
    }

    // Create bit mask
    uint32_t PinMask = (1UL << PinNum);

    // Read the selected pin from the IN register
    if ((PORT->Group[PortNum].IN.reg & PinMask) != 0)
    {
        return GPIO_HIGH;
    }
    else
    {
        return GPIO_LOW;
    }
}