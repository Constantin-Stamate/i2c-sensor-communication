#pragma once

#include <stdint.h>

constexpr uint8_t PACKET_HEAD = 0xAA;
constexpr uint8_t PAYLOAD_LENGTH = 3;
constexpr uint8_t PACKET_SIZE = 6;

enum SensorStatus : uint8_t {
    SENSOR_OK = 0,
    SENSOR_TIMEOUT = 1,
    SENSOR_OUT_OF_RANGE = 2,
    SENSOR_NOT_READY = 3
};

struct SensorData {
    uint16_t distance;
    SensorStatus status;
};

enum PacketResult : uint8_t {
    PACKET_OK,
    PACKET_INVALID_HEAD,
    PACKET_INVALID_LENGTH,
    PACKET_INVALID_CHECKSUM,
    PACKET_INVALID_PAYLOAD
};

uint8_t calculateChecksum(
    const uint8_t* data,
    uint8_t length
);

void encodePacket(
    const SensorData& data,
    uint8_t* packet
);

PacketResult decodePacket(
    const uint8_t* packet,
    uint8_t size,
    SensorData& data
);