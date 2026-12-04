#include <Arduino.h>
#include "pc_status.h"
#include "../../configs/config.h"
#include "../../configs/esp.h"

unsigned long val = 0;

void updatePCStatusValue() {
    val = analogRead(POWER_ON_STATUS_PIN);
}

PCStatus getPCStatus(unsigned long value) {
    if (value > PC_STATUS_ON_THRESHOLD) {
        return PC_STATUS_ON;
    }

    if (value == 0) {
        return PC_STATUS_UNPLUGGED;
    }

    return PC_STATUS_OFF;
}

String getPCStatusLabel(PCStatus status) {
    switch (status) {
        case PC_STATUS_ON: return "ON";
        case PC_STATUS_UNPLUGGED: return "Unplugged";
        default: return "OFF";
    }
}

String getPCStatusClass(PCStatus status) {
    switch (status) {
        case PC_STATUS_ON: return "status-on";
        case PC_STATUS_UNPLUGGED: return "status-unplugged";
        default: return "status-off";
    }
}