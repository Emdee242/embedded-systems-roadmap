#include "SensorTask.h"
#include <stdio.h>
#include "Mpu6500.h"
#include "CircularBuffer.h"
#include "Debouncer.h"
#include "esp_log.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
void sensorTaskEntry(void *parameters){
    SensorTaskParam *SensorParameter = static_cast<SensorTaskParam*>(parameters);
    QueueTask SensorQueueTaskEntry;
    static const constexpr char* TAG = "Sensor Task";
for(;;){
    SensorParameter->debounce->update();
        switch (SensorParameter->state) {
        case (CurrentState::ACTIVE):
        SensorQueueTaskEntry.QueueMessage = CurrentState::ACTIVE;
            if (SensorParameter->debounce->lift()) {
                SensorParameter -> state = CurrentState::IDLE;
            }
            if (*SensorParameter->Accelerometer = SensorParameter->mpu->measureAccel(); *SensorParameter->Accelerometer) {
                (*SensorParameter->Accelerometer)->get(SensorQueueTaskEntry.QueueVariables.ax, SensorQueueTaskEntry.QueueVariables.ay, SensorQueueTaskEntry.QueueVariables.az);
                SensorParameter->AccelBuffer->write(SensorQueueTaskEntry.QueueVariables.ax);
                SensorParameter->AccelBuffer->write(SensorQueueTaskEntry.QueueVariables.ay);
                SensorParameter->AccelBuffer->write(SensorQueueTaskEntry.QueueVariables.az);
            }
            if (*SensorParameter->Gyroscope = SensorParameter->mpu->measureGyro(); *SensorParameter->Gyroscope) {
                (*SensorParameter->Gyroscope)->get(SensorQueueTaskEntry.QueueVariables.gx, SensorQueueTaskEntry.QueueVariables.gy, SensorQueueTaskEntry.QueueVariables.gz);
                SensorParameter->GyroBuffer->write(SensorQueueTaskEntry.QueueVariables.gx);
                SensorParameter->GyroBuffer->write(SensorQueueTaskEntry.QueueVariables.gy);
                SensorParameter->GyroBuffer->write(SensorQueueTaskEntry.QueueVariables.gz);

            }
            break;
        case (CurrentState::IDLE):
        SensorQueueTaskEntry.QueueMessage = CurrentState::IDLE;
            if (SensorParameter->debounce->fall()) {
                SensorParameter -> state = CurrentState::ACTIVE;
            }
            break;
        default:
        ESP_LOGE(TAG, "Invalid State");
            break;
        }
        if(xQueueSendToBack(*SensorParameter->sensorHandle, &SensorQueueTaskEntry, pdMS_TO_TICKS( 30 )) != pdPASS){
            xQueueOverwrite(*SensorParameter->sensorHandle, &SensorQueueTaskEntry);
        };
}
}
