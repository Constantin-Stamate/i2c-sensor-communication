#pragma once

#include <Arduino.h>

#include "common/protocol/protocol.h"

class UltrasonicSensor {
public:
    UltrasonicSensor(
        uint8_t trigPin,
        uint8_t echoPin
    );

    void begin();

    SensorData read();

private:
    uint8_t trig;
    uint8_t echo;
};