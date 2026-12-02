#include <Arduino.h>
#include <Wire.h>

#include "config.h"
#include "i2c_master.h"

bool i2cMasterInit() {
    bool initialized = Wire.begin(
        I2C_SDA_PIN,
        I2C_SCL_PIN,
        I2C_CLOCK_HZ
    );

    if (!initialized) {
        return false;
    }

    Wire.setTimeOut(I2C_TIMEOUT_MS);

    return true;
}

I2CResult requestDistance(
    SensorData& data
) {
    uint8_t packet[PACKET_SIZE];

    size_t received = Wire.requestFrom(
        static_cast<uint8_t>(SLAVE_ADDRESS),
        static_cast<size_t>(PACKET_SIZE),
        true
    );

    if (received == 0) {
        return I2C_NO_RESPONSE;
    }

    if (received != PACKET_SIZE ||
        Wire.available() != PACKET_SIZE) {

        while (Wire.available()) {
            Wire.read();
        }

        return I2C_INCOMPLETE_PACKET;
    }

    for (uint8_t i = 0; i < PACKET_SIZE; i++) {
        packet[i] =
            static_cast<uint8_t>(Wire.read());
    }

    PacketResult result = decodePacket(
        packet,
        PACKET_SIZE,
        data
    );

    switch (result) {
        case PACKET_OK:
            return I2C_OK;

        case PACKET_INVALID_HEAD:
            return I2C_INVALID_HEAD;

        case PACKET_INVALID_LENGTH:
            return I2C_INVALID_LENGTH;

        case PACKET_INVALID_CHECKSUM:
            return I2C_INVALID_CHECKSUM;

        case PACKET_INVALID_PAYLOAD:
            return I2C_INVALID_PAYLOAD;
    }

    return I2C_INVALID_PAYLOAD;
}

const char* i2cResultMessage(
    I2CResult result
) {
    switch (result) {
        case I2C_OK:
            return "OK";

        case I2C_NO_RESPONSE:
            return "Slave no response or timeout";

        case I2C_INCOMPLETE_PACKET:
            return "Incomplete packet";

        case I2C_INVALID_HEAD:
            return "Invalid HEAD";

        case I2C_INVALID_LENGTH:
            return "Invalid LENGTH";

        case I2C_INVALID_CHECKSUM:
            return "Invalid CHECKSUM";

        case I2C_INVALID_PAYLOAD:
            return "Invalid PAYLOAD";
    }

    return "Unknown error";
}