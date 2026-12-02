#pragma once

#include <stdint.h>

#include "../buffer/buffer.h"

bool i2cSlaveInit(
    uint8_t address,
    SharedBuffer* buffer
);