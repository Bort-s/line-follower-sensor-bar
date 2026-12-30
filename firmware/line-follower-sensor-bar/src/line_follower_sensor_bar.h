#ifndef LINE_FOLLOWER_SENSOR_BAR_H
#define LINE_FOLLOWER_SENSOR_BAR_H

#include <Arduino.h>
#include <vector>

class SensorBar {
private:
    // Private sensor bar pin variables
    int pinMux1;
    int pinMux2;
    int pinS0;
    int pinS1;
    int pinS2;

public:
    // Weight assigned to each sensor
    int weight = 1000;
    // Microcontroller ADC resolution
    int resolution = 12;
    // Inverts sensor readings white-black track, black-white line
    bool inversion = false;
    // Calibration time, in ms
    unsigned long calibrationTime = 5000;
    std::vector<int> maxSensorValues;
    std::vector<int> minSensorValues;

    // True to see sensor readings while calibrating
    bool debug = false;
    // The larger the value, the longer the interval between serial prints
    unsigned long debugCooldown = 300; 


    SensorBar(int p1, int p2, int p3, int p4, int p5, int res = 12);

    void begin();

    std::vector<int> rawRead() const;

    std::vector<int> readBar() const;

    void calibrate();
};

#endif