#include "line_follower_sensor_bar.h"

// Initial object construct
SensorBar::SensorBar(int p1, int p2, int p3, int p4, int p5, int res) 
    : pinMux1(p1), pinMux2(p2), pinS0(p3), pinS1(p4), pinS2(p5), resolution(res) {}

// Pin Mode declaration
void SensorBar::begin() {
    pinMode(pinS0, OUTPUT);
    pinMode(pinS1, OUTPUT);
    pinMode(pinS2, OUTPUT);

    analogReadResolution(resolution);

    int range = (1 << resolution) - 1;

    maxSensorValues = std::vector<int>(16, 0);
    minSensorValues = std::vector<int>(16, range);
}

// Raw reading, returns sensor values as they are read from microcontroller
std::vector<int> SensorBar::rawRead() const {
    std::vector<int> rawValues(16);
    std::vector<bool> state(3);
    int li = 16;

    // Make 2 reads 8 times
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 3; j++) {
            state[j] = ((i >> j) & 1) != 0;
        }

        digitalWrite(pinS0, state[0] ? HIGH : LOW);
        digitalWrite(pinS1, state[1] ? HIGH : LOW);
        digitalWrite(pinS2, state[2] ? HIGH : LOW);

        delayMicroseconds(5);

        li--;
        rawValues[i] = analogRead(pinMux1);
        rawValues[li] = analogRead(pinMux2);
    }

    return rawValues;
}

std::vector<int> SensorBar::readBar() const {
    std::vector<int> rawValues = rawRead();
    // Initializes a vector with all values in 0 as default
    std::vector<int> fixedValues = std::vector<int>(16, 0);

    for (int i = 0; i < 16; i++) {
            // Do raw -> fixed if and only if the highest reading of the sensor while calibrating is indeed higher than lower reading of the sensor while calibrating
            if (minSensorValues[i] < maxSensorValues[i]) {
                // constrain the value in range from 0 to weight
                fixedValues[i] = constrain(
                map(rawValues[i],
                    inversion ? minSensorValues[i] : maxSensorValues[i],
                    inversion ? maxSensorValues[i] : minSensorValues[i],
                    0,
                    weight),
                0,
                weight
            );
        }
    }

    return fixedValues;
}

void SensorBar::calibrate() {
    // Saves the value at the start
    unsigned long start = millis();
    int debugCounter = 0;

    while (millis() - start < calibrationTime) {
        std::vector<int> rawValues = rawRead();

        for (int i = 0; i < 16; i++) {
            // if the new reading is higher than the saved highest reading, saves it as the new highest
            if (rawValues[i] > maxSensorValues[i]) {
                maxSensorValues[i] = rawValues[i];
            }

            // if the new reading is lower than the saved lowest reading, saves it as the new lowest
            if (rawValues[i] < minSensorValues[i]) {
                minSensorValues[i] = rawValues[i];
            }

            if (debug) {
                debugCounter++;

                if (debugCounter % debugCooldown == 0) {
                    for (int i = 0; i < 16; i++) {
                        Serial.print(rawValues[i]);
                        Serial.print("\t");
                    }
                    Serial.println("\t");
                }
            }
        }
    }
}