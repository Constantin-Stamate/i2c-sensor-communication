#include "task_sensor.h"
#include "config.h"

static UltrasonicSensor* ultrasonicSensor = nullptr;

static QueueHandle_t sensorQueue = nullptr;

static void taskSensor(void* parameter) {
    (void)parameter;

    TickType_t lastWakeTime =
        xTaskGetTickCount();

    for (;;) {
        SensorData data =
            ultrasonicSensor->read();

        xQueueOverwrite(
            sensorQueue,
            &data
        );

        vTaskDelayUntil(
            &lastWakeTime,
            pdMS_TO_TICKS(SENSOR_PERIOD_MS)
        );
    }
}

bool startSensorTask(
    UltrasonicSensor* sensor,
    QueueHandle_t queue
) {
    ultrasonicSensor = sensor;
    sensorQueue = queue;

    return xTaskCreate(
        taskSensor,
        "Sensor",
        2048,
        nullptr,
        1,
        nullptr
    ) == pdPASS;
}