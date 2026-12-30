# Line Follower Sensor Bar Library

16-sensor line follower bar library for https://github.com/Bort-s/line-follower-sensor-bar.

## Overview
A simple library designed to control a 16-sensor board, like the one mentioned above. You can get a raw reading of the sensors, calibrate the robot, or get a calibrated reading of the sensors.

## Features
- Beginner friendly
- Raw reading: read the 16 sensors' values as they are read from the microcontroller.
- Calibration: gets min and max values of many raw readings
- Fixed reading: makes a raw reading, then normalizes the value based on calibration.
- Weight: the maximum value of the normalized readings for every sensor.
- Inversion: Inverts sensor readings for white track/black line - black track/white line logic
- Has debugging options

## Compatibility
- Bar: Although the library is designed for the sensor bar mentioned above, you can use this library if your bar:
    1. Has 16 infrared reflectance optical sensors like QRE1113GR, QRE1114GR,  TCRT5000, TCRT1000, etc.
    2. Read those sensors through two 8-channel analog multiplexers.
- Hardware: ESP32, RP2040, STM32, and SAMD microcontrollers
- Software: Arduino framework-based IDEs such as ArduinoIDE or Platform IO

## Include it in your project
It depends on the IDE you are using. These are examples for Arduino IDE and Platform IO.

### Arduino IDE
1. Sketch
2. Include Library
3. ADD .ZIP library
4. Select the .ZIP file in your device

### Platform IO
1. Unzip
2. Copy the whole library 
3. Paste it in the /lib folder of your project

## Implementation

### Initialization
```c++
SensorBar mySensor(pinMux1, pinMux2, pinS0, pinS1, pinS2, adcResolution);
```
Initialize an object (your sensor bar), with the 5 needed pins as mandatory parameters and an optional adcResolution parameter. 

`pinMux1` and `pinMux2` are the pins you will be using for reading the sensor values. They must be an ADC pin.

`pinS0`, `pinS1`, and `pinS2` are the pins you will be using for controlling the multiplexer state. They must be a pin that can output a digital signal, like most GPIO pins.

`adcResolution` is the resolution of the readings. You can check your microcontroller ADC pin resolution and include it in the initialization. Default is 12.

### Properties
1. Weight
```c++
mySensor.weight;
```
An `int` that represents the maximum value readBar() returns for every sensor. Default is 1000.

2. Inversion
```c++
mySensor.inversion;
```
A `bool` that swaps how the sensor returns the fixed reading.

3. Calibration time
```c++
mySensor.calibrationTime;
```
An `unsigned long` that represents the time in ms of the duration of the calibration function. Default is 5000 ms (5 seconds).

4. Debug 
```c++
mySensor.debug;
```
A `bool` that decides whether the code will print in serial monitor the raw readings while calibrating. Default is false.

5. debugCooldown
```c++
mySensor.debugCooldown;
```
An `unsigned long` that represents the frequency of serial prints. The larger the value, the longer the interval between serial prints in calibration.

### Functions

1. Begin
```c++
mySensor.begin();
```
Begins the sensor.

WARNING: You must use this function before any other function to avoid any unexpected runtime error.

2. Raw reading
```c++
mySensor.rawRead();
```
Returns a `std::vector<int>` of the 16 values as they are read from the microcontroller

3. Read Bar
```c++
mySensor.readBar();
```
Returns a `std::vector<int>` of the 16 values normalized to compensate for difference between sensors and environmental conditions like lighting.

WARNING: You must use `calibrate()` function before this function.

4. Calibration
```c++
mySensor.calibrate();
```
Calibrates the sensor for mySensor.calibrationTime time. You must move the bar slowly through the line and ensure each sensor sees the line and the track.

## Code Example
```c++
#include <Arduino.h>
#include <line_follower_sensor_bar.h>

SensorBar mySensor(34, 35, 25, 26, 27);

void setup() {
    Serial.begin(115200);

    // Mandatory
    mySensor.begin();

    // Optional
    mySensor.weight = 100;
    mySensor.inversion = true;
    mySensor.calibrationTime = 8000;
    mySensor.debug = true;
    mySensor.debugCooldown = 600;

    // Mandatory if you are going to use readBar()
    mySensor.calibrate();
}

void loop() {
    std::vector<int> rawValues = mySensor.rawRead();

    std::vector<int> fixedValues = mySensor.readBar();

    /* 
    Line follower code
    */
}
```