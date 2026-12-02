#include <Arduino.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "config.h"

#include "common/serial_comm/serial_comm.h"

#include "i2c_master/i2c_master.h"
#include "alert/alert.h"

static const char* sensorStatusMessage(
    SensorStatus status
) {
    switch (status) {
        case SENSOR_OK:
            return "OK";

        case SENSOR_TIMEOUT:
            return "TIMEOUT";

        case SENSOR_OUT_OF_RANGE:
            return "OUT OF RANGE";

        case SENSOR_NOT_READY:
            return "NOT READY";
    }

    return "UNKNOWN";
}

static void fatalError(const char* message) {
    alertSet(false);

    printf("ERROR: %s\n", message);

    for (;;) {
        vTaskDelay(
            pdMS_TO_TICKS(1000)
        );
    }
}

static void taskMaster(void* parameter) {
    (void)parameter;

    TickType_t lastWakeTime =
        xTaskGetTickCount();

    for (;;) {
        SensorData data = {
            0,
            SENSOR_NOT_READY
        };

        I2CResult result =
            requestDistance(data);

        if (result != I2C_OK) {
            alertSet(false);

            printf(
                "I2C ERROR: %s\n",
                i2cResultMessage(result)
            );
        }
        else if (data.status != SENSOR_OK) {
            alertSet(false);

            printf(
                "I2C: OK | CHECKSUM: OK | "
                "SENSOR: %s\n",
                sensorStatusMessage(data.status)
            );
        }
        else {
            bool proximityAlert =
                data.distance <= ALERT_DISTANCE_CM;

            alertSet(proximityAlert);

            printf(
                "Distance: %u cm | "
                "CHECKSUM: OK | "
                "ALERT: %s\n",

                static_cast<unsigned int>(
                    data.distance
                ),

                alertIsActive() ? "ON" : "OFF"
            );
        }

        vTaskDelayUntil(
            &lastWakeTime,
            pdMS_TO_TICKS(MASTER_PERIOD_MS)
        );
    }
}

void setup() {
    serialCommInit(SERIAL_BAUD_RATE);

    printf("============================\n");
    printf("I2C Sensor Communication\n");
    printf("ESP32 - MASTER\n");
    printf("============================\n");

    alertInit(ALERT_LED_PIN);

    if (!i2cMasterInit()) {
        fatalError("I2C initialization failed");
    }

    printf(
        "Slave address: 0x%02X\n",
        static_cast<unsigned int>(
            SLAVE_ADDRESS
        )
    );

    printf(
        "Alert threshold: %u cm\n",
        static_cast<unsigned int>(
            ALERT_DISTANCE_CM
        )
    );

    if (xTaskCreate(
        taskMaster,
        "Master",
        4096,
        nullptr,
        1,
        nullptr
    ) != pdPASS) {

        fatalError("Master task creation failed");
    }

    printf("Master task: READY\n");
    printf("Starting periodic requests...\n");
}

void loop() {
    vTaskDelay(
        pdMS_TO_TICKS(1000)
    );
}