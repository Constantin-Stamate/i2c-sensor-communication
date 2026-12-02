#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "../buffer/buffer.h"

bool startBufferTask(
    SharedBuffer* buffer,
    QueueHandle_t queue
);