#include <Arduino.h>
#include <stdio.h>

#include "serial_comm.h"

void serialCommInit(uint32_t baudRate) {
    Serial.begin(baudRate);

    setvbuf(
        stdout,
        nullptr,
        _IONBF,
        0
    );
}