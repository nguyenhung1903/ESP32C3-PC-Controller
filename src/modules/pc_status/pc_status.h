#ifndef PC_STATUS_H
#define PC_STATUS_H

#include <Arduino.h>

enum PCStatus {
    PC_STATUS_ON,
    PC_STATUS_OFF,
    PC_STATUS_UNPLUGGED
};

extern unsigned long val;

void updatePCStatusValue();

PCStatus getPCStatus(unsigned long value);
String getPCStatusLabel(PCStatus status);
String getPCStatusClass(PCStatus status);

#endif