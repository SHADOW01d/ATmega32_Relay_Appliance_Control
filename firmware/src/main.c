/******************************************************************************
 *
 *  Project : Relay-Based Home Appliance Control System
 *  Device  : ATmega32
 *  Clock   : 8 MHz
 *
 ******************************************************************************/

#include "main.h"
#include "relay.h"
#include "button.h"
#include "delay.h"


/***************************************************************************
 * GPIO INITIALIZATION
 ***************************************************************************/

void GPIO_Init(void)
{

    /*------------- PORT A : INPUTS ----------------*/

    DDRA = 0x00;          // PA0-PA7 Input

    PORTA = 0xFF;         // Enable Internal Pull-up Resistors



    /*------------- PORT B : OUTPUTS ---------------*/

    DDRB = 0x3F;          // PB0-PB5 Output

    PORTB = 0x00;         // All outputs OFF



}


/***************************************************************************
 * STANDBY MODE
 ***************************************************************************/

void StandbyMode(void)
{

    relay1State = 0;
    relay2State = 0;

    PORTB &= ~(1<<RELAY1);
    PORTB &= ~(1<<RELAY2);

    PORTB |= (1<<LED_STANDBY);

    PORTB &= ~(1<<LED_ACTIVE);

    PORTB &= ~(1<<LED_FAULT);

    PORTB &= ~(1<<BUZZER);

}


/***************************************************************************
 * MASTER OFF
 ***************************************************************************/

void MasterOFF(void)
{

    relay1State = 0;
    relay2State = 0;

    PORTB &= ~(1<<RELAY1);

    PORTB &= ~(1<<RELAY2);

    PORTB |= (1<<LED_STANDBY);

    PORTB &= ~(1<<LED_ACTIVE);

}


/***************************************************************************
 * EMERGENCY MODE
 ***************************************************************************/

void EmergencyMode(void)
{

    relay1State = 0;
    relay2State = 0;

    PORTB &= ~(1<<RELAY1);

    PORTB &= ~(1<<RELAY2);

    PORTB &= ~(1<<LED_STANDBY);

    PORTB &= ~(1<<LED_ACTIVE);

    PORTB |= (1<<LED_FAULT);

    PORTB |= (1<<BUZZER);

}


/***************************************************************************
 * MAIN PROGRAM
 ***************************************************************************/

int main(void)
{

    GPIO_Init();

    /* Safe Startup */

    StandbyMode();



    while(1)
    {

        /*************************************************************
         * APPLIANCE 1 BUTTON
         *************************************************************/

        if(ButtonPressed(BTN_APP1))
        {

            Relay1_Toggle();

        }



        /*************************************************************
         * APPLIANCE 2 BUTTON
         *************************************************************/

        if(ButtonPressed(BTN_APP2))
        {

            Relay2_Toggle();

        }



        /*************************************************************
         * MASTER OFF BUTTON
         *************************************************************/

        if(ButtonPressed(BTN_MASTER))
        {

            MasterOFF();

        }



        /*************************************************************
         * EMERGENCY BUTTON
         *************************************************************/

        if(ButtonPressed(BTN_EMERGENCY))
        {

            EmergencyMode();


            /* Wait until emergency button released */

            while(!(PINA & (1<<BTN_EMERGENCY)));



            /* Wait for Master OFF button to recover system */

            while(1)
            {

                if(ButtonPressed(BTN_MASTER))
                {

                    PORTB &= ~(1<<LED_FAULT);

                    PORTB &= ~(1<<BUZZER);

                    StandbyMode();

                    break;

                }

            }

        }



        /*************************************************************
         * UPDATE LEDs
         *************************************************************/

        Relay_UpdateLED();



    }



    return 0;

}