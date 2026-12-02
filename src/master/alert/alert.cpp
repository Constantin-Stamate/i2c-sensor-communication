#include <Arduino.h>

#include "alert.h"

static uint8_t alertPin;

static bool alertActive = false;

void alertInit(uint8_t pin) {
    alertPin = pin;

    pinMode(alertPin, OUTPUT);

    alertSet(false);
}

void alertSet(bool active) {
    alertActive = active;

    digitalWrite(
        alertPin,
        active ? HIGH : LOW
    );
}

bool alertIsActive() {
    return alertActive;
}