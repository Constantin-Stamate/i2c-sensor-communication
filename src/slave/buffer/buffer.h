#pragma once

#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/portmacro.h"

#include "common/protocol/protocol.h"

class SharedBuffer {
public:
    void begin();

    void write(const SensorData& data);

    void read(uint8_t* destination);

private:
    uint8_t packet[PACKET_SIZE];

    portMUX_TYPE bufferMux =
        portMUX_INITIALIZER_UNLOCKED;
};