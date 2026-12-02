#include <Arduino.h>
#include <Wire.h>

#include "config.h"
#include "i2c_slave.h"

static SharedBuffer* sharedBuffer = nullptr;

static void onSlaveRequest() {
    uint8_t packet[PACKET_SIZE];

    sharedBuffer->read(packet);

    Wire.write(packet, PACKET_SIZE);
}

bool i2cSlaveInit(
    uint8_t address,
    SharedBuffer* buffer
) {
    sharedBuffer = buffer;

    Wire.onRequest(onSlaveRequest);

    bool initialized = Wire.begin(
        address,
        I2C_SDA_PIN,
        I2C_SCL_PIN,
        I2C_CLOCK_HZ
    );

    if (!initialized) {
        return false;
    }

    uint8_t initialPacket[PACKET_SIZE];

    sharedBuffer->read(initialPacket);

    Wire.slaveWrite(
        initialPacket,
        PACKET_SIZE
    );

    return true;
}