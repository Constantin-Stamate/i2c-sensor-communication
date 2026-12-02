#include "task_buffer.h"

static SharedBuffer* sharedBuffer = nullptr;

static QueueHandle_t sensorQueue = nullptr;

static void taskBuffer(void* parameter) {
    (void)parameter;

    SensorData data;

    for (;;) {
        if (xQueueReceive(
            sensorQueue,
            &data,
            portMAX_DELAY
        ) == pdTRUE) {

            sharedBuffer->write(data);
        }
    }
}

bool startBufferTask(
    SharedBuffer* buffer,
    QueueHandle_t queue
) {
    sharedBuffer = buffer;
    sensorQueue = queue;

    return xTaskCreate(
        taskBuffer,
        "Buffer",
        2048,
        nullptr,
        2,
        nullptr
    ) == pdPASS;
}