#include "sensor.h"
#include "config.h"

UltrasonicSensor::UltrasonicSensor(
    uint8_t trigPin,
    uint8_t echoPin
) : trig(trigPin), echo(echoPin) {}

void UltrasonicSensor::begin() {
    pinMode(trig, OUTPUT);
    pinMode(echo, INPUT);

    digitalWrite(trig, LOW);
}

SensorData UltrasonicSensor::read() {
    digitalWrite(trig, LOW);
    delayMicroseconds(2);

    digitalWrite(trig, HIGH);
    delayMicroseconds(10);

    digitalWrite(trig, LOW);

    unsigned long duration = pulseIn(
        echo,
        HIGH,
        SENSOR_TIMEOUT_US
    );

    if (duration == 0) {
        return {0, SENSOR_TIMEOUT};
    }

    uint16_t distance =
        static_cast<uint16_t>(
            (duration + 29UL) / 58UL
        );

    if (distance < 2 || distance > 400) {
        return {0, SENSOR_OUT_OF_RANGE};
    }

    return {distance, SENSOR_OK};
}