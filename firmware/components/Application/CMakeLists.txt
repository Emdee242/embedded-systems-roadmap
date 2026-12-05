idf_component_register( SRCS "src/Application.cpp"
                             "src/tasks/ProcessTask.cpp"
                             "src/tasks/ProcessTask.h"
                             "src/tasks/SensorTask.cpp"
                             "src/tasks/SensorTask.h"
                        INCLUDE_DIRS "include"
                        PRIV_REQUIRES Button
                                      CircularBuffer
                                      Debouncer
                                      Mpu6500
                                      SoftwareTimer
                                      esp_driver_i2c)
