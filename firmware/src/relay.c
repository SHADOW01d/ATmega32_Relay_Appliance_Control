#include "relay.h"

uint8_t relay1State = 0;
uint8_t relay2State = 0;

void Relay_UpdateLED(void)
{

    if(relay1State || relay2State)
    {
        PORTB |= (1<<LED_ACTIVE);
        PORTB &= ~(1<<LED_STANDBY);
    }

    else
    {
        PORTB |= (1<<LED_STANDBY);
        PORTB &= ~(1<<LED_ACTIVE);
    }

}
void Relay1_Toggle(void)
{

    relay1State ^=1;

    if(relay1State)

        PORTB |= (1<<RELAY1);

    else

        PORTB &= ~(1<<RELAY1);

    Relay_UpdateLED();

}
void Relay2_Toggle(void)
{

    relay2State ^=1;

    if(relay2State)

        PORTB |= (1<<RELAY2);

    else

        PORTB &= ~(1<<RELAY2);

    Relay_UpdateLED();

}
void Relay2_Toggle(void)
{

    relay2State ^=1;

    if(relay2State)

        PORTB |= (1<<RELAY2);

    else

        PORTB &= ~(1<<RELAY2);

    Relay_UpdateLED();

}