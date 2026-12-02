#pragma once

#include <stdint.h>

#include "common/protocol/protocol.h"

enum I2CResult : uint8_t {
    I2C_OK,
    I2C_NO_RESPONSE,
    I2C_INCOMPLETE_PACKET,
    I2C_INVALID_HEAD,
    I2C_INVALID_LENGTH,
    I2C_INVALID_CHECKSUM,
    I2C_INVALID_PAYLOAD
};

bool i2cMasterInit();

I2CResult requestDistance(
    SensorData& data
);

const char* i2cResultMessage(
    I2CResult result
);