#include "ProcessTask.h"
#include "SensorTask.h"
#include <stdio.h>
#include "Mpu6500.h"
#include "esp_log.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
void processTaskEntry(void *parameters){
    ProcessTaskParam *ProcessHandle = static_cast<ProcessTaskParam*>(parameters);
    QueueTask ProcessedMessage;
    static const constexpr char* TAG = "Process Task";
for(;;){
    if(xQueueReceive(*ProcessHandle->processHandle, &ProcessedMessage, pdMS_TO_TICKS(30)) == pdPASS){
        if(ProcessedMessage.QueueMessage == CurrentState::ACTIVE){
                ESP_LOGI(
                    TAG,
                    "Accelerometer:    X=%.4f       Y=%.4f       Z=%.4f",
                    ProcessedMessage.QueueVariables.ax,
                    ProcessedMessage.QueueVariables.ay,
                    ProcessedMessage.QueueVariables.az);
                    
                ESP_LOGI(
                    TAG,
                     "Gyroscope:        X=%.4f       Y=%.4f       Z=%.4f",
                    ProcessedMessage.QueueVariables.gx,
                    ProcessedMessage.QueueVariables.gy,
                    ProcessedMessage.QueueVariables.gz);
            }else if(ProcessedMessage.QueueMessage == CurrentState::IDLE){
            ESP_LOGI(TAG, "----------------------");
            }
        }else{
            ESP_LOGE(TAG, "timeout (empty queue)");
        }
        vTaskDelay(pdMS_TO_TICKS( 1000 ));
    }
}
