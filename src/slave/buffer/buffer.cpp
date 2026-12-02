#include "buffer.h"

void SharedBuffer::begin() {
    SensorData initialData = {
        0,
        SENSOR_NOT_READY
    };

    write(initialData);
}

void SharedBuffer::write(
    const SensorData& data
) {
    uint8_t localPacket[PACKET_SIZE];

    encodePacket(data, localPacket);

    portENTER_CRITICAL(&bufferMux);

    for (uint8_t i = 0; i < PACKET_SIZE; i++) {
        packet[i] = localPacket[i];
    }

    portEXIT_CRITICAL(&bufferMux);
}

void SharedBuffer::read(
    uint8_t* destination
) {
    portENTER_CRITICAL(&bufferMux);

    for (uint8_t i = 0; i < PACKET_SIZE; i++) {
        destination[i] = packet[i];
    }

    portEXIT_CRITICAL(&bufferMux);
}