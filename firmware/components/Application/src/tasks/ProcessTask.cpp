#include "ProcessTask.h"
#include "SensorTask.h"
#include <stdio.h>
#include "Mpu6500.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
void processTaskEntry(void *parameters){
    ProcessTaskParam *ProcessHandle = static_cast<ProcessTaskParam*>(parameters);
    QueueTask ProcessedMessage;
    static const constexpr char* TAG = "Process Task";
for(;;){
    if(xQueueReceive(*ProcessHandle->processHandle, &ProcessedMessage, pdMS_TO_TICKS(30)) == pdPASS){
        if(ProcessedMessage.QueueMessage == CurrentState::ACTIVE){
                ESP_LOGI(TAG, "Accelerometer:       ");
                ESP_LOGI(TAG, ProcessedMessage.QueueVariables.ax);
                ESP_LOGI(TAG, "       ");
                ESP_LOGI(TAG, ProcessedMessage.QueueVariables.ay);
                ESP_LOGI(TAG, "       ");
                ESP_LOGI(TAG, ProcessedMessage.QueueVariables.az);
                ESP_LOGI(TAG, "Gyroscope:       ");
                ESP_LOGI(TAG, ProcessedMessage.QueueVariables.gx);
                ESP_LOGI(TAG, "       ");
                ESP_LOGI(TAG, ProcessedMessage.QueueVariables.gy);
                ESP_LOGI(TAG, "       ");
                ESP_LOGI(TAG, ProcessedMessage.QueueVariables.gz);
            }else{
            ESP_LOGI(TAG, "----------------------");
            }
        }else{
            ESP_LOGE(TAG, "timeout (empty queue)");
        }
        vTaskDelay(pdMS_TO_TICKS( 1000 ));
    }
}
