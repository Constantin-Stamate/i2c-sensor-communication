#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "../sensor/sensor.h"

bool startSensorTask(
    UltrasonicSensor* sensor,
    QueueHandle_t queue
);