#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>

extern bool relay1Held;
extern bool relay2State;

void initRelay();

void relay1Press(unsigned long holdMs);
void serviceRelay1();

void relay2Set(bool state);
void relay2Toggle();

#endif