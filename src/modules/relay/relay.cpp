#include <Arduino.h>
#include "relay.h"
#include "../../configs/config.h"
#include "../../configs/esp.h"
#include "../led/led.h"

bool relay1Held = false;
bool relay2State = false;

unsigned long relay1PressEndAt = 0;
unsigned long relay1LastHoldMs = RELAY1_DEFAULT_HOLD_MS;

void initRelay() {
    pinMode(RELAY1_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);

    digitalWrite(RELAY1_PIN, RELAY_OFF);
    digitalWrite(RELAY2_PIN, RELAY_OFF);
}

void relay1Press(unsigned long holdMs) {
    digitalWrite(RELAY1_PIN, RELAY_ON);

    relay1Held = true;
    relay1PressEndAt = millis() + holdMs;
    relay1LastHoldMs = holdMs;

    blinkLED(2);
}

void serviceRelay1() {
    if (relay1Held &&
        (long)(millis() - relay1PressEndAt) >= 0) {

        digitalWrite(RELAY1_PIN, RELAY_OFF);
        relay1Held = false;
    }
}

void relay2Set(bool state) {
    relay2State = state;

    digitalWrite(
        RELAY2_PIN,
        relay2State ? RELAY_ON : RELAY_OFF
    );

    blinkLED(2);
}

void relay2Toggle() {
    relay2Set(!relay2State);
}