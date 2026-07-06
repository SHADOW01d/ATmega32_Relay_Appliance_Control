#ifndef MAIN_H
#define MAIN_H

#define F_CPU 8000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#define TRUE 1
#define FALSE 0

/*---------------INPUT BUTTONS---------------*/

#define BTN_APP1      PA0
#define BTN_APP2      PA1
#define BTN_MASTER    PA2
#define BTN_EMERGENCY PA3

/*---------------OUTPUTS---------------------*/

#define RELAY1 PB0
#define RELAY2 PB1

#define LED_STANDBY PB2
#define LED_ACTIVE  PB3
#define LED_FAULT   PB4

#define BUZZER PB5

/*---------------FUNCTIONS-------------------*/

void GPIO_Init(void);

void StandbyMode(void);

void EmergencyMode(void);

void MasterOFF(void);

#endif