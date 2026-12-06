#include "Application.h"
#include <stdio.h>
#include "tasks/ProcessTask.h"
#include "tasks/SensorTask.h"
#include "CircularBuffer.h"
#include "Debouncer.h"
#include "SoftwareTimer.h"
#include "Button.h"
#include "Mpu6500.h"
#include "esp_log.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
void Application::start() {
    CoreButton.begin();
    CoreTimer.reset();
    CoreTimer.setTimer(readInterval);
    CoreMPU.begin(i2cAppBusHandle, mpuAppDevHandle);
    CoreMPU.sleep(0);
    CoreMPU.cycle(0);
    CoreMPU.configAccel(0, 0);
    CoreMPU.configGyro(0, 0);
    CoreTaskParam.button = &CoreButton;
    CoreTaskParam.debounce = &CoreDebouncer;
    CoreTaskParam.timer = &CoreTimer;
    CoreTaskParam.AccelBuffer = &AccelBuffer;
    CoreTaskParam.GyroBuffer = &GyroBuffer;
    CoreTaskParam.mpu = &CoreMPU;
    CoreTaskParam.Accelerometer = &Accelerometer;
    CoreTaskParam.Gyroscope = &Gyroscope;
    startQueue = xQueueCreate(1, sizeof(QueueTask));
    if(startQueue == nullptr){
        ESP_LOGE(TAG, "Queue creation failed!");
        return;
    }
    CoreTaskParam.sensorHandle = &startQueue;
    CorePTaskParam.processHandle = &startQueue;
    xTaskCreate(sensorTaskEntry, "sensor task", 4096, &CoreTaskParam, 2, nullptr);
    xTaskCreate(processTaskEntry, "process task", 4096, &CorePTaskParam, 1, nullptr);
}