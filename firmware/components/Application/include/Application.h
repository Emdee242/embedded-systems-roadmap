#ifndef APPLICATION_H
#define APPLICATION_H
#include "../src/tasks/ProcessTask.h"
#include "../src/tasks/SensorTask.h"
#include "driver/i2c_master.h"
#include "CircularBuffer.h"
#include "Debouncer.h"
#include "SoftwareTimer.h"
#include "Button.h"
#include "Mpu6500.h"
#include <optional>
#include "driver/i2c_master.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
class Application {
  private:
    const uint8_t buttonPin = 7;
    Button CoreButton{buttonPin};
    Debouncer CoreDebouncer{CoreButton};
    CircularBuffer AccelBuffer;
    CircularBuffer GyroBuffer;
    Mpu6500 CoreMPU;
    SoftwareTimer CoreTimer;
    std::optional<AccelerometerReading> Accelerometer;
    std::optional<GyroscopeReading> Gyroscope;
    SensorTaskParam CoreTaskParam{};
    ProcessTaskParam CorePTaskParam{};
    QueueHandle_t startQueue;
    static constexpr const char* TAG = "App Task";
    i2c_master_bus_handle_t i2cAppBusHandle;
    i2c_master_dev_handle_t mpuAppDevHandle;
    unsigned long readInterval = 1000;
  public:
    void start();
    void update();
};
#endif