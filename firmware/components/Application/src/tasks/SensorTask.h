#ifndef SENSORTASK_H
#define SENSORTASK_H
#include "Mpu6500.h"
#include "CircularBuffer.h"
#include "Debouncer.h"
#include "SoftwareTimer.h"
#include "Button.h"
#include <optional>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
enum class CurrentState { IDLE, ACTIVE };
struct SensorTaskParam{
Mpu6500 *mpu;
CircularBuffer *AccelBuffer;
CircularBuffer *GyroBuffer;
Debouncer *debounce;
SoftwareTimer *timer;
Button *button;
CurrentState state = CurrentState::IDLE;
std::optional<AccelerometerReading> *Accelerometer;
std::optional<GyroscopeReading> *Gyroscope;
QueueHandle_t *sensorHandle;
static const constexpr char* TAG = "Sensor Task";
};
struct SensorVariables{
    float ax;
    float ay;
    float az;
    float gx;
    float gy;
    float gz;
};
struct QueueTask{
CurrentState QueueMessage;
SensorVariables QueueVariables;
};
void sensorTaskEntry(void *parameters);
#endif