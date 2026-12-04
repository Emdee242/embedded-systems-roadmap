#include "include/Mpu6500.h"
#include <stdio.h>
#include <cstdint>
#include <optional>
#include "driver/i2c_master.h"
#include "esp_log.h"
Mpu6500::Mpu6500(TwoWire& tw) : MpuWire(tw){};
Logger firstLog;
Result Mpu6500::beginWrite(i2c_master_bus_handle_t i2cBusHandle, i2c_master_dev_handle_t mpuDevHandle){
    i2c_master_bus_config i2c_mst_config = {
    .clk_source = I2C_CLK_SRC_DEFAULT,
    .i2c_port = I2C_PORT,
    .scl_io_num = I2C_SCL_PIN,
    .sda_io_num = I2C_SDA_PIN,
    .glitch_ignore_cnt = I2C_GLITCH_IGNORE_CNT,
    .flags.enable_internal_pullup = false,
    };

    esp_err_t errKey = i2c_new_master_bus(&i2c_mst_config, &i2cBusHandle);
    if(errKey == ESP_ERR_INVALID_ARG){
        return Result::INVALID_ARG_BUS;
    }else if(errKey == ESP_ERR_NO_MEM){
        return Result::NO_MEM_BUS;
    }else if(errKey == ESP_ERR_NOT_FOUND){
        return Result::ERR_NO_BUS;
    }

    i2c_device_config_t i2c_dev_config = {
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    .device_address = MPU_ADDRESS,
    .scl_speed_hz = MPU_SCL_SPEED,
    };

    errKey = i2c_master_bus_add_device(i2cBusHandle, &i2c_dev_config, &mpuDevHandle);
    if(errKey == ESP_OK){
        return Result::SUCCESS;
    }else if(errKey == ESP_ERR_INVALID_ARG){
        return Result::INVALID_ARG_DEV;
    }else if(errKey == ESP_ERR_NO_MEM){
        return Result::NO_MEM_DEV;
    }
}
uint8_t Mpu6500::read(i2c_master_dev_handle_t mpuDevHandle, uint8_t registerAddress) {
    uint8_t registerValue;
    ESP_ERROR_CHECK(i2c_master_transmit_receive(mpuDevHandle, &registerAddress, sizeof(registerAddress), &registerValue, 1, -1));
    return registerValue;
}
void Mpu6500::write(i2c_master_dev_handle_t mpuDevHandle, uint8_t registerAddress,
                    uint8_t registerValue, uint8_t value,
                    uint8_t mask) {
        uint8_t writeValue = (registerValue & ~mask) | value && mask;
        uint8_t dataWrite[] = {
                                registerAddress,
                                writeValue
        };
        ESP_ERROR_CHECK(i2c_master_transmit(mpuDevHandle, dataWrite, sizeof(dataWrite), -1));
    }
Result Mpu6500::begin() {

    Result tempResult = beginWrite(i2cBusHandle, mpuDevHandle);
    if (tempResult == Result::SUCCESS) {
        uint8_t tempRead = read(mpuDevHandle, WHO_AM_I_REGISTER);
        esp_err_t whoCheck = i2c_master_transmit_receive(mpuDevHandle, &WHO_AM_I_REGISTER, sizeof(WHO_AM_I_REGISTER), &tempRead, 1, -1);
        if(whoCheck == ESP_OK){
            if (tempRead == WHO_AM_I_VALUE) {
                isMpuReady = true;
                ESP_LOGI(TAG, "Successful");
                return Result::SUCCESS;
            } else {
                isMpuReady = false;
                ESP_LOGE(TAG, "Invalid WHO_AM_I value");
                return Result::INVALID_REG_VALUE;
            }
        } else if(whoCheck == ESP_ERR_INVALID_RESPONSE){
            isMpuReady = false;
            ESP_LOGE(TAG, "NACK response, WHO_AM_I read failed (check physical wiring and pin configuration)");
            return Result::INVALID_RESPONSE_REG;
        } else if(whoCheck == ESP_ERR_INVALID_ARG){
            isMpuReady = false;
            ESP_LOGE(TAG, "Invalid argument, WHO_AM_I read failed");
            return Result::INVALID_ARG_REG;
        } else if(whoCheck == ESP_ERR_TIMEOUT){
            isMpuReady = false;
            ESP_LOGE(TAG, "Timeout, WHO_AM_I read failed (check SDA and SCL pins and the physical wiring)");
            return Result::TIMOUT_REG;
        }
    } else if (tempResult == Result::INVALID_ARG_BUS) {
        isMpuReady = false;
        ESP_LOGE(TAG, "Invalid argument, bus initialization failed");
        return tempResult;
    } else if (tempResult == Result::NO_MEM_BUS) {
        isMpuReady = false;
        ESP_LOGE(TAG, "No memory, bus initialization failed");
        return tempResult;
    } else if (tempResult == Result::ERR_NO_BUS) {
        isMpuReady = false;
        ESP_LOGE(TAG, "No available bus in the MPU sensor");
        firstLog.Log("Invalid register address", Severity::ERROR);
        return tempResult;
    } else if (tempResult == Result::INVALID_ARG_DEV) {
        isMpuReady = false;
        ESP_LOGE(TAG, "Invalid argument, device initialization failed");
        firstLog.Log("Unrecognized error", Severity::ERROR);
        return tempResult;
    } else if (tempResult == Result::NO_MEM_DEV) {
        isMpuReady = false;
        ESP_LOGE(TAG, "No memory, device initialization failed");
        firstLog.Log("Timeout", Severity::ERROR);
        return tempResult;
    } else if(tempResult == Result::INVALID_RESPONSE_REG){
        isMpuReady = false;
        ESP_LOGE(TAG, "No memory, bus initialization failed");
        firstLog.Log("non-existing return type, check current endTransmission "
                     "documentation and hardware wiring",
                     Severity::ERROR);
        return Result::NULL_RETURN_TYPE;
    } else if(tempResult == Result::INVALID_ARG_REG){
        isMpuReady = false;
        firstLog.Log("Timeout", Severity::ERROR);
        return tempResult;
    } else if(tempResult == Result::TIMEOUT_REG){
        isMpuReady = false;
        firstLog.Log("Timeout", Severity::ERROR);
        return tempResult;
    }
}
Result Mpu6500::sleep(bool x) {
    if (isMpuReady) {
        Result tempResult;
        tempResult = beginWrite(POWER_MANAGEMENT_REGISTER);
        if (tempResult == Result::SUCCESS) {
            std::optional<int> tempRead;
            uint8_t SLEEP_MASK = 1 << 6;
            uint8_t value = x * SLEEP_MASK;
            tempRead = read();
            if (tempRead) {
                write(POWER_MANAGEMENT_REGISTER, tempRead, value, SLEEP_MASK);
                return Result::SUCCESS;
            } else {
                firstLog.Log("Number of bytes read from the sleep method is "
                             "not the requested amount",
                             Severity::ERROR);
                return Result::INVALID_REG_LENGTH;
            }
        } else {
            firstLog.Log("sleep write operation failed", Severity::ERROR);
            return Result::ERROR;
        }
    } else {
        firstLog.Log("MPU sleep operation failed (check begin function)",
                     Severity::ERROR);
        return Result::INVALID_SENSOR;
    }
}
Result Mpu6500::cycle(bool x) {
    if (isMpuReady) {
        Result tempResult;
        tempResult = beginWrite(POWER_MANAGEMENT_REGISTER);
        if (tempResult == Result::SUCCESS) {
            std::optional<int> tempRead;
            uint8_t CYCLE_MASK = 1 << 5;
            uint8_t value = x * CYCLE_MASK;
            tempRead = read();
            if (tempRead) {
                write(POWER_MANAGEMENT_REGISTER, tempRead, value, CYCLE_MASK);
                return Result::SUCCESS;
            } else {
                firstLog.Log("Number of bytes read from the cycle method is "
                             "not the requested amount",
                             Severity::ERROR);
                return Result::INVALID_REG_LENGTH;
            }
        } else {
            firstLog.Log("MPU cycle write operation failed", Severity::ERROR);
            return Result::ERROR;
        }
    } else {
        firstLog.Log("MPU cycle operation failed (check begin function)",
                     Severity::ERROR);
        return Result::INVALID_SENSOR;
    }
}
Result Mpu6500::signalReset(bool x) {
    if (isMpuReady) {
        Result tempResult;
        tempResult = beginWrite(USER_CONTROL_ADDRESS);
        if (tempResult == Result::SUCCESS) {
            std::optional<int> tempRead;
            uint8_t SIGNAL_RESET_MASK = 1 << 0;
            uint8_t value = x * SIGNAL_RESET_MASK;
            tempRead = read();
            if (tempRead) {
                write(USER_CONTROL_ADDRESS, tempRead, value, SIGNAL_RESET_MASK);
                return Result::SUCCESS;
            } else {
                firstLog.Log("Number of bytes read from the generalReset "
                             "method is not the requested amount",
                             Severity::ERROR);
                return Result::INVALID_REG_LENGTH;
            }
        } else {
            firstLog.Log("general reset write operation failed",
                         Severity::ERROR);
            return Result::ERROR;
        }
    } else {
        firstLog.Log(
            "MPU general reset operation failed (check begin function)",
            Severity::ERROR);
        return Result::INVALID_SENSOR;
    }
}
Result Mpu6500::accelReset(bool x) {
    if (isMpuReady) {
        Result tempResult;
        tempResult = beginWrite(SIGNAL_PATH_RESET_ADDRESS);
        if (tempResult == Result::SUCCESS) {
            std::optional<int> tempRead;
            uint8_t ACCEL_RESET_MASK = 1 << 1;
            uint8_t value = x * ACCEL_RESET_MASK;
            tempRead = read();
            if (tempRead) {
                write(SIGNAL_PATH_RESET_ADDRESS, tempRead, value,
                      ACCEL_RESET_MASK);
                return Result::SUCCESS;
            } else {
                firstLog.Log("Number of bytes read from the accelReset method "
                             "is not the requested amount",
                             Severity::ERROR);
                return Result::INVALID_REG_LENGTH;
            }
        } else {
            firstLog.Log("accelerometer reset write operation failed",
                         Severity::ERROR);
            return Result::ERROR;
        }
    } else {
        firstLog.Log(
            "MPU accelerometer reset operation failed (check begin function)",
            Severity::ERROR);
        return Result::INVALID_SENSOR;
    }
}

Result Mpu6500::gyroReset(bool x) {
    if (isMpuReady) {
        Result tempResult;
        tempResult = beginWrite(SIGNAL_PATH_RESET_ADDRESS);
        if (tempResult == Result::SUCCESS) {
            std::optional<int> tempRead;
            uint8_t GYRO_RESET_MASK = 1 << 2;
            uint8_t value = x * GYRO_RESET_MASK;
            tempRead = read();
            if (tempRead) {
                write(SIGNAL_PATH_RESET_ADDRESS, tempRead, value,
                      GYRO_RESET_MASK);
                return Result::SUCCESS;
            } else {
                firstLog.Log("Number of bytes read from the gyroReset method "
                             "is not the requested amount",
                             Severity::ERROR);
                return Result::INVALID_REG_LENGTH;
            }
        } else {
            firstLog.Log("gyrometer reset write operation failed",
                         Severity::ERROR);
            return Result::ERROR;
        }
    } else {
        firstLog.Log(
            "MPU gyroscope reset operation failed (check begin function)",
            Severity::ERROR);
        return Result::INVALID_SENSOR;
    }
}

Result Mpu6500::configAccel(bool x, bool y) {
    if (isMpuReady) {
        uint8_t configRate = (x << 1) | y;
        switch (configRate) {
        case (0):
            accelConfigRate = 16384;
            break;
        case (1):
            accelConfigRate = 8192;
            break;
        case 3:
            accelConfigRate = 4096;
            break;
        case 4:
            accelConfigRate = 2048;
            break;
        default:
            accelConfigRate = 16384;
            break;
        }
        Result tempResult;
        tempResult = beginWrite(ACCEL_CONFIG_ADDRESS);
        if (tempResult == Result::SUCCESS) {
            std::optional<int> tempRead;
            uint8_t CONFIG_ACCEL_MASK = (1 << 3) | (1 << 4);
            uint8_t CONFIG_ACCEL_VALUE = (y << 3) | (x << 4);
            tempRead = read();
            if (tempRead) {
                write(ACCEL_CONFIG_ADDRESS, tempRead, CONFIG_ACCEL_VALUE,
                      CONFIG_ACCEL_MASK);
                return Result::SUCCESS;
            } else {
                firstLog.Log("Number of bytes read from the configAccel method "
                             "is not the requested amount",
                             Severity::ERROR);
                return Result::INVALID_REG_LENGTH;
            }
        } else {
            firstLog.Log("accelerometer configuration write operation failed",
                         Severity::ERROR);
            return Result::ERROR;
        }
    } else {
        firstLog.Log("MPU acceleration configure operation failed (check begin "
                     "function)",
                     Severity::ERROR);
        return Result::INVALID_SENSOR;
    }
}
Result Mpu6500::configGyro(bool x, bool y) {
    if (isMpuReady) {
        uint8_t configRate = (x << 1) | y;
        switch (configRate) {
        case (0):
            gyroConfigRate = 131;
            break;
        case (1):
            gyroConfigRate = 65.5;
            break;
        case 3:
            gyroConfigRate = 32.8;
            break;
        case 4:
            gyroConfigRate = 16.4;
            break;
        default:
            gyroConfigRate = 131;
            break;
        }
        Result tempResult;
        tempResult = beginWrite(GYRO_CONFIG_ADDRESS);
        if (tempResult == Result::SUCCESS) {
            std::optional<int> tempRead;
            uint8_t CONFIG_GYRO_MASK = (1 << 3) | (1 << 4);
            uint8_t CONFIG_GYRO_VALUE = (y << 3) | (x << 4);
            tempRead = read();
            if (tempRead) {
                write(GYRO_CONFIG_ADDRESS, tempRead, CONFIG_GYRO_VALUE,
                      CONFIG_GYRO_MASK);
                return Result::SUCCESS;
            } else {
                firstLog.Log("Number of bytes read from the configGyro method "
                             "is not the requested amount",
                             Severity::ERROR);
                return Result::INVALID_REG_LENGTH;
            }
        } else {
            firstLog.Log("gyroscope configuration write operation failed",
                         Severity::ERROR);
            return Result::ERROR;
        }
    } else {
        firstLog.Log(
            "MPU gyroscope configure operation failed (check begin function)",
            Severity::ERROR);
        return Result::INVALID_SENSOR;
    }
}
std::optional<AccelerometerReading> Mpu6500::measureAccel() {
    if (isMpuReady) {
        Result tempResult = beginWrite(ACCEL_ADDRESS);
        if (tempResult == Result::SUCCESS) {
            AccelerometerReading Accelerometer;
            int storeRequest;
            storeRequest = MpuWire.requestFrom(MPU_ADDRESS, 6);
            if (storeRequest < 6) {
                firstLog.Log("Number of bytes read from measureAccel method is "
                             "below the requested amount",
                             Severity::ERROR);
                return {};
            } else {
                uint8_t accel_X_H;
                uint8_t accel_X_L;
                uint8_t accel_Y_H;
                uint8_t accel_Y_L;
                uint8_t accel_Z_H;
                uint8_t accel_Z_L;
                accel_X_H = MpuWire.read();
                accel_X_L = MpuWire.read();
                Accelerometer.x = accel_X_H << 8;
                Accelerometer.x |= accel_X_L;
                accel_Y_H = MpuWire.read();
                accel_Y_L = MpuWire.read();
                Accelerometer.y = accel_Y_H << 8;
                Accelerometer.y |= accel_Y_L;
                accel_Z_H = MpuWire.read();
                accel_Z_L = MpuWire.read();
                Accelerometer.z = accel_Z_H << 8;
                Accelerometer.z |= accel_Z_L;
                Accelerometer.aX = Accelerometer.x / accelConfigRate;
                Accelerometer.aY = Accelerometer.y / accelConfigRate;
                Accelerometer.aZ = Accelerometer.z / accelConfigRate;
                return Accelerometer;
            }

        } else {
            firstLog.Log("acceleration read operation failed", Severity::ERROR);
            return {};
        }

    } else {
        firstLog.Log(
            "MPU measure acceleration operation failed (check begin function)",
            Severity::ERROR);
        return {};
    }
}

std::optional<GyroscopeReading> Mpu6500::measureGyro() {
    if (isMpuReady) {
        Result tempResult = beginWrite(ACCEL_ADDRESS);
        if (tempResult == Result::SUCCESS) {
            GyroscopeReading Gyroscope;
            int storeRequest;
            storeRequest = MpuWire.requestFrom(MPU_ADDRESS, 6);
            if (storeRequest < 6) {
                firstLog.Log("Number of bytes read from measureGyro method is "
                             "below the requested amount",
                             Severity::ERROR);
                return {};
            } else {
                uint8_t gyro_X_H;
                uint8_t gyro_X_L;
                uint8_t gyro_Y_H;
                uint8_t gyro_Y_L;
                uint8_t gyro_Z_H;
                uint8_t gyro_Z_L;
                gyro_X_H = MpuWire.read();
                gyro_X_L = MpuWire.read();
                Gyroscope.x = gyro_X_H << 8;
                Gyroscope.x |= gyro_X_L;
                gyro_Y_H = MpuWire.read();
                gyro_Y_L = MpuWire.read();
                Gyroscope.y = gyro_Y_H << 8;
                Gyroscope.y |= gyro_Y_L;
                gyro_Z_H = MpuWire.read();
                gyro_Z_L = MpuWire.read();
                Gyroscope.z = gyro_Z_H << 8;
                Gyroscope.z |= gyro_Z_L;
                Gyroscope.gX = Gyroscope.x / gyroConfigRate;
                Gyroscope.gY = Gyroscope.y / gyroConfigRate;
                Gyroscope.gZ = Gyroscope.z / gyroConfigRate;
                return Gyroscope;
            }
        } else {
            firstLog.Log("gyroscope read operation failed", Severity::ERROR);
            return {};
        }
    } else {
        firstLog.Log(
            "MPU measure gyroscope operation failed (check begin function)",
            Severity::ERROR);
        return {};
    }
}