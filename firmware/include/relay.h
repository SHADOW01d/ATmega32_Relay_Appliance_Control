#ifndef RELAY_H
#define RELAY_H

#include "main.h"

extern uint8_t relay1State;
extern uint8_t relay2State;

void Relay1_Toggle(void);

void Relay2_Toggle(void);

void Relay_UpdateLED(void);

#endif