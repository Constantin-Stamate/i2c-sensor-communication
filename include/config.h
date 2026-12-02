#pragma once

#include <stdint.h>

constexpr uint8_t SLAVE_ADDRESS = 0x12;

constexpr uint8_t I2C_SDA_PIN = 21;
constexpr uint8_t I2C_SCL_PIN = 22;

constexpr uint8_t SENSOR_TRIG_PIN = 5;
constexpr uint8_t SENSOR_ECHO_PIN = 18;

constexpr uint8_t ALERT_LED_PIN = 23;

constexpr uint16_t ALERT_DISTANCE_CM = 15;

constexpr uint16_t SENSOR_PERIOD_MS = 100;
constexpr uint16_t MASTER_PERIOD_MS = 300;

constexpr uint32_t SERIAL_BAUD_RATE = 9600;
constexpr uint32_t I2C_CLOCK_HZ = 100000;

constexpr uint32_t SENSOR_TIMEOUT_US = 30000;
constexpr uint16_t I2C_TIMEOUT_MS = 50;