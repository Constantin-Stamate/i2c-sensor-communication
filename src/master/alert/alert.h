#pragma once

#include <stdint.h>

void alertInit(uint8_t pin);

void alertSet(bool active);

bool alertIsActive();