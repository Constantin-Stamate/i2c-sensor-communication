#include <Arduino.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "config.h"

#include "common/serial_comm/serial_comm.h"

#include "sensor/sensor.h"
#include "buffer/buffer.h"
#include "i2c_slave/i2c_slave.h"

#include "tasks/task_sensor.h"
#include "tasks/task_buffer.h"

static UltrasonicSensor sensor(
    SENSOR_TRIG_PIN,
    SENSOR_ECHO_PIN
);

static SharedBuffer buffer;

static QueueHandle_t sensorQueue = nullptr;

static void fatalError(const char* message) {
    printf("ERROR: %s\n", message);

    for (;;) {
        vTaskDelay(
            pdMS_TO_TICKS(1000)
        );
    }
}

void setup() {
    serialCommInit(SERIAL_BAUD_RATE);

    printf("============================\n");
    printf("I2C Sensor Communication\n");
    printf("ESP32 - SLAVE\n");
    printf("============================\n");

    sensor.begin();

    buffer.begin();

    sensorQueue = xQueueCreate(
        1,
        sizeof(SensorData)
    );

    if (sensorQueue == nullptr) {
        fatalError("Queue creation failed");
    }

    if (!i2cSlaveInit(
        SLAVE_ADDRESS,
        &buffer
    )) {
        fatalError("I2C initialization failed");
    }

    if (!startBufferTask(
        &buffer,
        sensorQueue
    )) {
        fatalError("Buffer task creation failed");
    }

    if (!startSensorTask(
        &sensor,
        sensorQueue
    )) {
        fatalError("Sensor task creation failed");
    }

    printf(
        "I2C address: 0x%02X\n",
        static_cast<unsigned int>(
            SLAVE_ADDRESS
        )
    );

    printf("Sensor task: READY\n");
    printf("Buffer task: READY\n");
    printf("Waiting for master requests...\n");
}

void loop() {
    vTaskDelay(
        pdMS_TO_TICKS(1000)
    );
}