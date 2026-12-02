#include "protocol.h"

uint8_t calculateChecksum(
    const uint8_t* data,
    uint8_t length
) {
    uint8_t checksum = 0;

    for (uint8_t i = 0; i < length; i++) {
        checksum ^= data[i];
    }

    return checksum;
}

void encodePacket(
    const SensorData& data,
    uint8_t* packet
) {
    packet[0] = PACKET_HEAD;
    packet[1] = PAYLOAD_LENGTH;

    packet[2] = static_cast<uint8_t>(
        data.distance >> 8
    );

    packet[3] = static_cast<uint8_t>(
        data.distance & 0xFF
    );

    packet[4] = static_cast<uint8_t>(
        data.status
    );

    packet[5] = calculateChecksum(
        packet,
        PACKET_SIZE - 1
    );
}

PacketResult decodePacket(
    const uint8_t* packet,
    uint8_t size,
    SensorData& data
) {
    if (size != PACKET_SIZE) {
        return PACKET_INVALID_LENGTH;
    }

    if (packet[0] != PACKET_HEAD) {
        return PACKET_INVALID_HEAD;
    }

    if (packet[1] != PAYLOAD_LENGTH) {
        return PACKET_INVALID_LENGTH;
    }

    uint8_t checksum = calculateChecksum(
        packet,
        PACKET_SIZE - 1
    );

    if (checksum != packet[5]) {
        return PACKET_INVALID_CHECKSUM;
    }

    if (packet[4] > SENSOR_NOT_READY) {
        return PACKET_INVALID_PAYLOAD;
    }

    uint16_t distance =
        (static_cast<uint16_t>(packet[2]) << 8)
        | packet[3];

    SensorStatus status =
        static_cast<SensorStatus>(packet[4]);

    if (status == SENSOR_OK &&
        (distance < 2 || distance > 400)) {
        return PACKET_INVALID_PAYLOAD;
    }

    if (status != SENSOR_OK && distance != 0) {
        return PACKET_INVALID_PAYLOAD;
    }

    data.distance = distance;
    data.status = status;

    return PACKET_OK;
}