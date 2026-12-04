#include <Arduino.h>
#include "led.h"
#include "../../configs/esp.h"

void initLED() {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);
}

void blinkLED(int times, int delayMs) {
    for (int i = 0; i < times; i++) {
        digitalWrite(LED_PIN, LOW);
        delay(delayMs);

        digitalWrite(LED_PIN, HIGH);
        delay(delayMs);
    }
}