#ifndef MPU6500_H
#define MPU6500_H
#include <stdio.h>
#include "driver/i2c_master.h"
#include <cstdint>
#include <optional>
enum class Result {
    SUCCESS,
    INVALID_ARG_BUS,
    NO_MEM_BUS,
    ERR_NO_BUS,
    INVALID_ARG_DEV,
    NO_MEM_DEV,
    INVALID_RESPONSE_REG,
    INVALID_ARG_REG,
    TIMEOUT_REG,
    INVALID_REG_VALUE,
    INVALID_INIT
};

struct AccelerometerReading {
  private:
    int16_t x{};
    int16_t y{};
    int16_t z{};
    float aX{};
    float aY{};
    float aZ{};
    friend class Mpu6500;

  public:
    void get(float& x1, float& y2, float& z3) const {
        x1 = aX;
        y2 = aY;
        z3 = aZ;
    }
};
struct GyroscopeReading {
  private:
    int16_t x{};
    int16_t y{};
    int16_t z{};
    float gX{};
    float gY{};
    float gZ{};
    friend class Mpu6500;

  public:
    void get(float& x1, float& y2, float& z3) const {
        x1 = gX;
        y2 = gY;
        z3 = gZ;
    }
};
class Mpu6500 {
  private:
  // Registers
    static constexpr uint8_t POWER_MANAGEMENT_REGISTER = 0x6B;
     uint8_t MPU_ADDRESS = 0x68;
    static constexpr uint8_t SIGNAL_PATH_RESET_ADDRESS = 0x68;
    static constexpr uint8_t USER_CONTROL_ADDRESS = 0x6A;
    static constexpr uint8_t ACCEL_CONFIG_ADDRESS = 0x1C;
    static constexpr uint8_t GYRO_CONFIG_ADDRESS = 0x1B;
    static constexpr uint8_t WHO_AM_I_REGISTER = 0x75;
    static constexpr uint8_t GYRO_ADDRESS = 0x43;
    static constexpr uint8_t ACCEL_ADDRESS = 0x3B;
    static constexpr uint8_t WHO_AM_I_VALUE = 0x70;

   // Configuration Parameters 
    static constexpr i2c_port_num_t I2C_PORT = 0;
    static constexpr gpio_num_t I2C_SDA_PIN = GPIO_NUM_8;
    static constexpr gpio_num_t I2C_SCL_PIN = GPIO_NUM_9;
    static constexpr uint8_t I2C_GLITCH_IGNORE_CNT = 7;
    static constexpr uint32_t MPU_SCL_SPEED = 100000;
    i2c_master_bus_handle_t i2cBusHandle;
    i2c_master_dev_handle_t mpuDevHandle;

    static constexpr const char *TAG = "MPU DRIVER";
    float accelConfigRate = 16384;
    float gyroConfigRate = 131;
    bool isMpuReady = false;
    Result beginWrite(i2c_master_bus_handle_t &i2cBusHandle, i2c_master_dev_handle_t &mpuDevHandle);
    uint8_t read(i2c_master_dev_handle_t mpuDevHandle, uint8_t registerAddress);
    void write(i2c_master_dev_handle_t mpuDevHandle, uint8_t registerAddress,
                    uint8_t registerValue, uint8_t value,
                    uint8_t mask);

  public:
    Result begin(i2c_master_bus_handle_t i2cBeginBusHandle, i2c_master_dev_handle_t mpuBeginDevHandle);
    void setMpuAddress(uint8_t x) { MPU_ADDRESS = x; }
    Result sleep(bool x);
    Result cycle(bool x);
    Result signalReset(bool x);
    Result accelReset(bool x);
    Result gyroReset(bool x);

    Result configAccel(bool x, bool y);
    Result configGyro(bool x, bool y);
    std::optional<AccelerometerReading> measureAccel();
    std::optional<GyroscopeReading> measureGyro();
};
#endif