# Milestone 1 — Embedded C++ Foundations

Five small classes, built day by day, each one adding a new C++ concept on top of the last. Tested entirely in Wokwi / Serial Monitor — no physical hardware yet.

---

###### Embedded Utility Library

**What it is:**
A combined reusable library containing the components developed throughout Milestone 1.

**Components:**
- Led
- Button
- Debouncer
- Timer
- Circular Buffer
- Logger

**Structure:**
![Architecture diagram](../assets/Diagram/embedded_utility_library.svg)

**Usage:**
```cpp
Led embedLED(8);
Button embedButton(7);
Debouncer embedDebounce(embedButton);
Timer embedTimer;
CircularBuffer embedBuffer;
void setup(){
embedLED.begin();
embedButton.begin();
Serial.begin(9600);
embedTimer.setTimer(300);
embedTimer.reset();
}
bool buttonPressed = true;
void loop(){
if(embedDebounce.fall()){
if(buttonPressed){
  embedTimer.reset();
  buttonPressed = false;
  embedLED.on();
  embedBuffer.write(1);
}
  if(embedTimer.intervalPassed()){
    if(embedLED.ledState()){
    embedLED.off();
    embedBuffer.write(0);  
    }else{
      embedLED.on();
      embedBuffer.write(1);
    }
  }
}else{
  embedLED.off();
  buttonPressed = true;
}
}
```
**Known Limitations:** The file contains the main code of all the components involved. Which will change when the .ino files are converted to .cpp and .h files in milestone 4.
Superseded in Milestone 4: logic moved into Application. See “Application (State Machines)” in Milestone 4.


# Milestone 2 — Hardware Communication
Four communication protocols, built day by day. These will be the foundations which the drivers will rely upon. ested entirely in Wokwi / Serial Monitor — no physical hardware yet.

---

## Day 1 - UART Echo Communication Protocol Practice

**What it is:**
A function demonstrating UART protocol and data exchange between the board and the serial monitor.

**Public API**

- `Serial.begin()` — configures the UART hardware's timing.
- `Serial.available()` — returns the amount of valid bytes sitting in the recieving RX buffer.
- `Serial.read()` — returns in ASCII value, the first valid byte in the RX buffer (). It returns -1 when the buffer is empty.
- `Serial.print(x)` — sends the parameter from the TX buffer to the serial monitor.

**Usage**

```cpp
void setup(){
Serial.begin(9600);
}
char incomingString;
void loop(){
if(Serial.available()){
  incomingString = Serial.read();
  Serial.print(incomingString);
  if(incomingString == '\n'){
    Serial.println();
  }
}
}
```
**Known limitations:** UART has a lower transfer than modern communication protocols (I2C, SPI).

---

## Day 2 — Datasheet Reading & Bit Manipulation

**What it is:** Not a driver — this was a research and skill-building exercise: locating a real register in a sensor's datasheet, and separately practicing the bitwise operations needed to work with register values correctly.

**Findings**

- Sensor: MPU6050
- Register: WHO_AM_I
- Address: 0x75
- Expected value: 0x68

**Bit manipulation practice**

Practiced check/set/clear operations on a simulated register value (0x68), using a bitmask and AND/OR/AND-NOT — confirming bit 5 was set, then demonstrating that OR unconditionally sets a bit (no change, since it was already 1) and AND-with-complement clears it while leaving every other bit untouched.

```cpp
uint8_t registerVal = 0x68;
uint8_t bitMask = 1 << 5;
uint8_t readBit = registerVal & bitMask;        // check
uint8_t convertOne = registerVal | bitMask;      // set
uint8_t convertZero = registerVal & ~bitMask;    // clear
```

**Known limitations:** This is preparation work, not yet connected to real hardware — the WHO_AM_I register hasn't actually been read over I2C yet; that's Day 3.

---

## Day 3 - I2C Communication Protocol Practice
**What it is:** Not a driver - this was a skill-building exercise: mapping out the i2c arduino based functions and i2c communication protocol architecture in my head and practicing it on a dummy WHO_AM_I register.

**Findings**

- Sensor: MPU6050
- Register: WHO_AM_I
- Address: 0x75
- Expected value: 0x68

**I2C Protocol practice**

Practiced Wire functions on the dummy WHO_AM_I register of the mpu address. stating the mpu sensor address and establishing the master-slave connection. sending the dummy WHO_AM_I register address and reading the value from it.

```cpp
#include <Wire.h>
void setup(){
Serial.begin(9600);
Wire.begin();
int mpuRegister = 0x75;
int mpuAddress = 0x68;
int consoleOutput;
Wire.beginTransmission(mpuAddress);
Wire.write(mpuRegister);
Wire.endTransmission(true);
Wire.requestFrom(mpuAddress, 1);
consoleOutput = Wire.read();
Serial.print(consoleOutput, HEX);
}
void loop(){
}
```
**Known limitations:** This is practice work and hasn't been tested on real hardware. It is also using arduino based functions instead of the esp idf functions. Which will come later in the roadmap.

---

## Day 4 - SPI COmmunication Protocol Practice
**What it is:** Not a driver - this is a skill-building exercise: understanding the arduino based spi functions and how to apply them to a bmp280 sensor due to spi not being supported on my mpu6050 sensor.

**Public API**
- `SPISettings.mySettings(speedMax, dataOrder, dataMode)` - configures the protocol using the given settings (speedMax for maximum supported speed, dataOrder for msb or lsb and dataMode for the mode decided upon).
- `SPI.beginTransaction(mySettings)` - this initiates the clock line and "flips" it.
- `SPI.transfer(data)` - this transmits the data while simultaneously sending data back to the esp32.
- `SPI.endTransaction()` - this flips back the clock line to its idle state

**Findings**

- Sensor: BMP280
- Register: chip_id
- Address: 0xD0
- Expected value: 0x58

**SPI Protocol practice**

Practiced SPI arduino based functions on a dummy chip_id register of the bmp address (all for illustrative purposes, i do not intend on using this sensor). using a function to select the pin, specifying my address and switching the transaction state to read mode. then reading a value from it.

```cpp
#include <SPI.h>
SPISettings mySettings(1000000, MSBFIRST, SPI_MODE0);
int idRegister = 0xD0;
int holdData;
void setup(){
  pinMode(8, OUTPUT);
  SPI.begin();
  Serial.begin(9600);
}
void loop(){
SPI.beginTransaction(mySettings);
digitalWrite(8, LOW);
SPI.transfer(idRegister | 0x80);
holdData = SPI.transfer(0x00);
Serial.println(holdData, HEX);
digitalWrite(8, HIGH);
SPI.endTransaction();
}
```
**Known limitatios:** The SPI communication protocol is not natively supported by the mpu6050. which is the sensor i will be using throught the roadmap. This is why i used the bmp280 sensor to demonstrate and practice. This does not affect the structure of the roadmap or the end goal (Iot node) due to them predominantly using the I2C communication protocol.

---

# Milestone 3 — Driver Development

Starting of the implementation of my own sensor (MPU6050) driver foundation. 

**Task done**
Scanned through the mpu6050 register map datasheet and jotted down the specifics of the registers I think will be important for implementation of the driver.

##Findings

####Sample Rate Divider Register
- Address: 0x19
- Expected value:
- Findings: configures sample rate for the mpu 6050

####Configuration
- Address: 0x24
- Expected value: 0
- Findings: configures FSYNC for gyroscope and accelerometer.

####Gyroscope Configuration
- Address: 0x1B
- Expected value: 
- Findings: for configuration and self test of gyroscope.

##Accelerometer Configuration
- Address: 0x1C
- Expected value: 
- Findings: for configuration and self test of accelerometer.

##Interrupt Enable
- Address: 0x38
- Expected value: 
- Findings: enables a variable change when a change in state happens in the mpu.

##Temperature Measurements
- Address: 0x41, 0x42
- Expected value: 
- Findings: returns the most recent temperature readings.

##Accelerometer Measurements
- Address: 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40
- Expected value: 
- Findings: returns the most recent accelerometer readings.

##Gyroscope Measurements
- Address: 0x43, 0x44, 0x45, 0x46, 0x47, 0x48
- Expected value: 
- Findings: returns the most recent gyroscope readings.

##Signal Path Reset
- Address: 0x68
- Expected value: 
- Findings: used for resetting analogue and digital signal paths of the gyroscope, accelerometer and temperature sensor.

##User Control
- Address: 0x68
- Expected value: 
- Findings: allows for either disable or enable of fifo buffer

##Power Management
- Address: 0x68
- Expected value: 
- Findings: Used to configure power settings and clock source.

##Who Am I
- Address: 0x75
- Expected value: 
- Findings: verifies identity of device. as well as if a connection was established.

**Known limitations:** Not all registers scanned and acknowledged will be useful to the implementation of driver. So there are some registers listed that will not be used.

---

##Day 5 - Refactoring
**Expectation** To cleanly print the accelerometer and gyroscope measure values of the esp32 c3 supermini on my serial monitor.

**Reality** The serial monitor showed the who am i value being different from the expected value of 0x68. This made me backtrack and realize that i bought the wrong mpu sensor (mpu6500 and not mpu6050).

**Resulting Changes** Adjusting the who_am_i value to the expected one, replacing the former assumed mpu name with the current one and reflecting this error on my codebase, engineering notes as well as my personal note.

---

# Milestone 4 - Firmware Architecture

Refactoring current project repo into several layers (Application -> Service, Driver -> Hardware Abstraction -> Hardware)

---

## Day 1 - Header/Source Seperation

**Task done** Seperation of my .ino projects into three files: .h for the header, .cpp for the source file and .ino for the main implementation

**Known Limitations** some classes take in other classes for their construction parameters (mpu driver, debouncer, embedded-systems-roadmap). Due to arduino based projects not being able to use headers outside the project folder scope, i had to duplicate those specific object parameters (header and source file) into where they are called. This should and will be changed in due time. When project restructuring is done.

---

## Day 2 - Abstraction & Virtual Functions

**Task done** Studying about abstract interfaces and practicing virtual functions.

**Reality** The purpose of this concept is to allow/enable reusability of class methods. So my application layer can accept data from a method irrespective of which class it came from. I decided against implementing this due to the nature of my project and how it revolves around one sensor (mpu6500).

**Known Limitation** Not implemented because it does not improve or add any value to the project. Exists for educational purposes and recognizing the pattern or use when its implementation is needed.

---

## Day 3 - State Machines

**Task done** Implementing a state machine in the place of scattered if-else flags in my application.

**Reality** The state machine implementation required an application for it to be implemented. Or scattered if-else flags at least. The debouncer would have been a suitable candidate if i had plans to scale it up or the flags passed two. This led me to creating an application which used the state machine with two states (idle and active).

**Known Limitation** The current state machine is relatively crude and will be refined in the future depending on how much i scale the project.

---

## Day 4 - Static Allocation & Dependency Direction Checks

**Task done** I didn't learn or change the codebase today. I mostly checked for static allocations and any dependency (#include) errors. I checked the circular buffer for possible static allocations and went through the entire codebase for wrong directory includes. Including reverses like drivers calling the application.

**Reality** The circular buffer utilized an array and integer for position of head and tail. So there was not any static allocation. The dependency direction was also fine. As i had already made sure the directories were included well when debugging using hardware.

**Known Limitation** None.

---

## Day 5 - Full Refactor (Merging prototype code with the main codebase)

**Task done** No change to codebase. Today was for full refactoring. Debugging the code till it works.

**Reality** This day was relatively short as i had already made sure the code worked the day before using an esp32-c3 microcontroller and mpu6500 sensor. I focused on checking for errors and overlooked syntax flaws.

**Known Limitation** None.

---

###### Application

**What it is:** An application layer containing components developed through Milestone 1.


**Components:**
- Button
- Debouncer
- Circular Buffer
- MPU 6500 Driver
- SoftwareTimer
- Logger

**Structure:**
![Architecture diagram](../assets/Diagram/state_machine_application.svg)

**Usage:**
```cpp
Application mainApplication;
void setup() {
mainApplication.start();
}

void loop() {
mainApplication.update();
}
```

###### State Machine
```cpp
enum class CurrentState{
IDLE,
ACTIVE
};
```
**Known Limitations** Current state machine implementation only contains two states. No idea of how much this would fare in accordance to professional standards.

---

# Milestone 5 - Firmware Architecture

Tooling and Verification. Using software to verify and fix syntax and semantics.

---

## Day 1 - Project Organization
**What it is** Organize into clean folders and fix all remaining compiler warnings

**Reality** Nothing was done today. Every organization and fixes were done during milestone 4.

**Known Limitations** None.

---

## Day 2 - Formatting & Static Analysis
**What it is** Using clang-format to format my code into one consistent style and using cppckeck to catch real bugs that were unnoticed by the compiler.

**Reality** Each of the tasks were done accordingly. No unexpected learning curves or "problems" were encountered here.

**Known Limitations** None.

---

## Day 3 - Assertions & Unit Testing
**What it is** Using assertion checks for affirmations. It stops when the code behaves unexpectedly due to its inputs themselves. ("this must be true here. If it isn’t, stop the program and tell me where."). And unit tests to verify code entirely through the laptop.

**Reality** The asserts were done on all the core files and no drivers. This was due to drivers interacting directly with hardware and therefore having very little "user-code dependency". The unit test was only done on the circular buffer due to its independency from hardware. different from the rest of the individual code files.
- The circular buffer source file has an assert in both write and read function to confirm if the isArrayFull variable never exceeds 1024. It terminates if it does. 
- The circular buffer header file has a static assert to check if the size of the array (1024) has a non multiple of 2 stored in it. It terminates if it does.
- The debouncer header file has an assert in its setBounceTime class to check if the reference bounce time is bigger than the inputted minimum debounce time and smaller than the maximum debounce time
- The software timer source file has an assert to check if the machines recorded time is equal to zero. It also has a second assert to check if the interval for intermittent flags is set to zero. Both terminates if they do.
- The circular_buffer_test first_test function tests for if the circular buffer can successfully read its first write. And move the head and tail accordingly
- The circular_buffer_test second_test function tests for if the circular buffer can successfully read its first write after the array is full. And move the head and tail variables accordingly.
- The circular_buffer_test third_test function tests for if the circular buffer can successfully overwrite the oldest write after it is full, if i can read from the new oldest write and if the tail and head moves accordingly.

**Known Limitations** The assert and unit tests were done on not all of the projects. Asserts due to the nature of the rest of the projects and unit testing due to the dependencies i would have to integrate for the rest of the codebase to be hardware independent (for the test).

---

## Day 4 - Unit Testing & Code Review
**What it is** Reviewing my codebase through the lens of an outsider. Imitating the perspective of a hiring manager and such.

**Reality** I noticed my code used almost the same redundant if statements for each mpu driver method. So i added a helper (beginWrite, read and write). These functions accept the variables and do the register manipulation internally. This reduced the codebase and increased readability.
I included two additional tests to circular buffer to check for each possible unique use case and converted read to an std::optional. Replacing the return 0 with an std::optional removed that ambiguity and code error.

**Known Limitations** Not all of the core or drivers were unit tested. Only one (circular buffer) was unit tested due to its independence on hardware and nature of topic (was not learnt to be implemented in the current project).

---

# Milestone 6 - FreeRTOS

Learning about FreeRTOS and how to run concurrent tasks.

---

## Day 1 - FreeRTOS Tasks
**What it is** Build a task reading a sensor.

**Reality** I created a FreeRTOS task reading a sensor in 1000 second succession. The build involved pointer allocation, static funcions understanding, and how to allocate a void pointer to a class. I decided to pass in the SensorTask class itself for void parameter pointer to point to and not mpu driver because passing to the mpu driver would involve me creating an mpu driver pointer independent of the already declared CoreMPU.

**Components**
- Mpu6500 CoreMPU{Wire} - This is an mpu object inside the SensorTask class.
- std::optional<AccelerometerReading> Accelerometer - A accelerometer class of std::optional wrapper type (can contain a accelerometer that may or may not be empty).
- std::optional<GyroscopeReading> Gyroscope - A gyroscope class of std::optional wrapper type (can contain a gyroscope that may or may not be empty).
- static void task1 (void *parameters) - This is the main function. In it is the main loop and the code that reads and prints from the gyroscope and accelerometer sensor.
- void start() - This is the function that goes into void setup() in the main arduino based file. It pre configures the mpu driver, serial monitor and calls the xTaskCreate function that begins the whole task.

**Usage:**
```cpp
#include "src/Application/tasks/SensorTask.h"
SensorTask Task1;
void setup() { Task1.start(); }

void loop() {}
```

**Known Limitations** Today was used for a test build. It is not the real applied application and as such, does not and is not tested for multiple tasks. It also does not make use of task handles.

---

## Day 2 - Priorities
**What it is** This is a purely theoretical day. Aimed at understanding why a higher priority task can starve a lower priority one of CPU time without certain API calls.

**Reality** I read about the vTaskDelay function, how it counts time depending on number of ticks and how to change to milliseconds by using the pdMS_TO_TICKS() macro. I also read about the vTaskDelayUntil function. Which is almost the same as the vTaskDelay function except, it calculates time relative to the alloted time and time taken for each task to execute (100 ticks regardless of how long the task ran for).

**Usage:**
```cpp
void vTaskFunction( void * pvParameters )
{
    char * pcTaskName;

    const TickType_t xDelay250ms = pdMS_TO_TICKS( 250 );

    pcTaskName = ( char * ) pvParameters;


    for( ;; )
    {
        vPrintLine( pcTaskName );
        vTaskDelay( xDelay250ms );
    }
}
```

**Known Limitations** It does not calculate the blocking time relative the the time taken for the whole task to run and the time alloted for each cycle. It dedicates 250 ticks for each blocked state regardless of the time taken for the task to run. Not really a limitation but it is good to know such an alternative exists.

---

## Day 3 - Queues
**What it is** Understanding the concept of two tasks using one queue to achieve a singular goal. Why it is necessary (faster task execution, code allocation and much more) and the apis involved (xQueueCreate, xQueueSendToBack etc.)

**Reality** I integrated the queue concept with my application. Delegating two main tasks between two files; `sensorTask` for using the mpu driver api to measure the values in real time and `processTask` to process these values and send them to the serial monitor.

The sensorTask has a 1 second delay between each read. This means every physical change will take around 1 second to reflect in the serial monitor. This followed the design choice i choose of outputting to the serial monitor every second when the button is pressed.

**Known Limitations** The 1 second delay (not a limitation but a design choice though). It also lacks proper error logging.

---

## Day 4 - Mutexes
**What it is** How one task can interrupt another task or access variable currently being modified mid session. Copying corrupted variables or causing output interleaving. This task involves learning about mutexes and wrapping my logger with a mutex for one task to "wait for its turn".

**Reality** After integrating the mutex with my logger, i added the logger to my application. I made this decision because the application lacked proper error logging. This made me to modify the original application by modifying the original `processTask` pointer to point to two objects and not one. By putting them in a pointer struct that the file uses as its parameter.

**Known Limitation** None.

---

## Day 5 - Semaphores & Timers
**What it is** Understanding how to signal to a task when an event happens instead of the task continuously checking if an event has occured. This reduces processing time as you spend less cpu time checking for events.

**Reality** After going through the kernel book of all the necessary topics and apis, i proceeded to implementing it. My application does not need the implementation of a software timer though, since it makes use of intermittent pauses to print values to the serial monitor and i am making use of a single device (mpu sensor).

### How Software Timers Work
The rtos software timer makes use of the devices tick count to calculate time and actuate callbacks during the end of said time.
They are created using the xTimerCreate api and accept six parameters:
`    buttonTimer = xTimerCreate("buttonTimer", pdMS_TO_TICKS(1000), pdTRUE, NULL, buttonCallback);`
"buttonTimer" is purely for debugging purposes, to name the particular timer during compile time.

pdMS_TO_TICKS(1000) specifies the timeframe of each callback (specified to be 1 second).

pdTRUE is to create the timer as an autoreload timer (intermittently fire).

NULL is there because i do not need an ID due to the nature of the experiment file.

buttonCallback is the function to be executed during the end period of each 1 second timeframe.

it returns the handle of the timer which will be used by the xTimerStart api during the api call inside the implementation function.

#### Implementation
```
TimerHandle_t buttonTimer = xTimerCreate("buttonTimer", pdMS_TO_TICKS(1000), pdTRUE, NULL, buttonCallback);    
void printButton(void *param){
    for(;;){
if(xSemaphoreTake(buttonSemaphore, portMAX_DELAY) == pdTRUE){
    xTimerStart(buttonTimer, pdMS_TO_TICKS(0));
            Serial.println("Thy button is pressed!!!");
        }

    }
}
```

### How Semaphores Work
Semaphores have multiple uses, including mutexes. But in accordance to an ISR or software timer, they communicate using a kind of buffer, kind of. Only this buffer transmits signals and not actual data. Instead of the function continuously checking for data, it waits for the isr or software timer to "alarm" it when a change has occured.

The functions "wait" for data using this api:
xSemaphoreTake(buttonSemaphore, portMAX_DELAY)
buttonSemaphore is the semaphore handle that the two functions communicate in
portMAX_DELAY is how much time it would take waiting for an input in the semaphore (which is indefinately in this case).

The implementation shown below demonstrates how it is used.

[View Semaphore & Software Timer Experimental Implementation](../experiments/FreeRTOS/timer.ino)

**Known Limitations** Experiment does not make use of the timer ID.

---

## Day 6 - ISR & Dual-Core Checks
**What it is** This is a purely theoretical day. I learnt about Interrupt Service Requests and their relation to my micrcontroller cores. How to create an interrupt and well as its service request, as well as the logic going on internally during interrupt creation and usage.

**Reality** I integrated the ISR concept learnt to the timer experiment class created. I also decided on using my delay function on the printing task instead. As this would make the code easier to modify if i wanted to change the print intervals. Or remove it entirely.

### ISR Experiment
It detects a button fall or rise and sends a signal through the semaphore. Alerting the main task function through the ISR. 

The interrupt is created using an arduino specific function:
`    attachInterrupt(buttonPin, buttonInterrupt, FALLING);`

buttonPin is the pin which the button is attached to.

buttonInterrupt is the ISR function that the isr sends the signal to.

FALLING is the interrupt context.

The implementation shown below demonstrates how it is used.

[View Semaphore & Software Timer Experimental Implementation](../experiments/FreeRTOS/timer.ino)

**Known Limitation** I make use of an arduino based interrupt function in the experiment. And since i will be moving to an entirely different ide (esp idf), i might be required to modify that aspect of the function to an esp based function.

---

# Milestone 3 — ESP IDF

A migration from the arduino IDE to the official ESP-IDF. An official porting

---

## Day 1 - Installation & idf.py basics
**What it is** Installing the Espressif toolchain and learning about program structure and APIS.

**Reality** The migration is to be done in steps. The first step is for me to get comfortable using ESP specific APIs and be more familiar with its terminologies and have a general mental model of how it works. So It also involved making a hello world experiment build/project. And Therefore, I used the ESP-IDF extention and not the PlatformIO because several reasons:
- It uses a different project structure than what i wish to learn. (The ESP build structure).
- It is a generalized extention for many micro-controllers. So will have less IDF specific functionality that the esp idf extention itself.

## Hello World Experiment
It just prints a Hello World string in 1000 millisecond succession.

[View Hello World Implementation](../experiments/ESP-IDF/hello_world/main/hello_world.cpp)

**Known Limitations** Its an experiment. And my knowledge remains largely incomplete yet.

---

## Day 2 - Components, Logging & configuration
**What it is** Porting one project from Arduino IDE to the ESP IDF, adding logging and configuring its CMake file.

**Reality** I chose the circular buffer due to its ease of porting. The task was of several steps; Check circular buffer for arduino dependent functions and its general structure, read related esp idf documentation, create buffer folder as well as include directory (where the header will reside), Configure its CMake file, Copy contents from arduino directory into respective ESP-IDF directories, remove arduino based functions (if any) and configure to be ESP IDF intensive.

**Known Limitations** None.

---

## Day 4 - Finish Porting Firmware
**What it is** Reconfiguration of the entire Arduino Codebase to ESP-IDF dependent architecture.

**Reality** I removed some pre-existing architecture and code due to the ESP-IDF already having those features. Some included my logger in both the mpu6500 driver and the application. Since the porting of the arduino based code to ESP-IDF is done, i created a tag for the final arduino based version and i also am moving it to the [Experiments](../experiments/embedded-systems-roadmap) folder

**Known Limitation** None.
