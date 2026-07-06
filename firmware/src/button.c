#include "button.h"
#include "delay.h"

uint8_t ButtonPressed(uint8_t pin)
{
    if(!(PINA & (1<<pin)))
    {
        Debounce();

        if(!(PINA & (1<<pin)))
        {
            while(!(PINA & (1<<pin)));

            return TRUE;
        }
    }

    return FALSE;
}