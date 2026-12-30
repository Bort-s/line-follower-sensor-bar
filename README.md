# Custom Line Follower Sensor Bar
A 16-sensor bar designed to be used on a line follower

![header](assets/3d-render-sensor-bar-top.png)

## Overview
PCB design of a compact sensor bar that uses 16 QRE1113GR to detect white and black and 2 74HC4051D analog multiplexers to read the bar, two sensors at a time, with just 2 ADC pins and 3 GPIO pins. It uses a 1 mm pitch FPC connector with a standard 8-pin 2.54 mm THT header.

The board is intended to be used on line follower robots, specifically on [this](https://github.com/Bort-s/project-spedy). 

The board measures 116 mm x 34 mm. The sensor spacing is 7 mm. It has four M2 screw holes for attaching two supports (two holes per support) that connect it to the line follower's body.

## Key features
Although there are several options on the market for line follower sensor bars, these are some key advantages of this design:
1. 16 sensors give high resolution of the line, especially good for high speeds and closed curves
2. Using 2 multiplexers gives the bar a good balance between reading speed and microcontroller pins used.
3. It has a curved shape, which helps the robot in curves.
4. Makes analog readings, which gives a better image of the robot position than many digital sensor bars
5. Optimized weight to reduce inertia force and increase speed.
6. It has a power LED, which doesn't affect performance but gives more personality than plain commercial options

## Project files

### /sensor-bar
In this folder you can find the files to create the sensor bar by yourself, such as schematic, PCB gerber and source files, a step file and the BOM.

### /testing-module
In this folder you can find the files of a testing module. You can optionally build this module along the sensor bar if you want to test it or code it without having the body of the line follower. You can connect it to a protoboard, or directly to your microcontroller.

### /firmware
Here you will find a simple library (can directly download [here](https://github.com/Bort-s/line-follower-sensor-bar/releases/download/Arduino_Framework/line-follower-sensor-bar.zip)) to read the sensor bar. You can find more details in library's README file.

## Pinout
| Pin | Name | Description |
| :---: | :---: | :---: |
| 1 | 5V | 5V input ** |
| 2 | GND | GND source of your microcontroller |
| 3 | MUX1 | 1 ADC pin of your microcontroller, reads first 8 sensors |
| 4 | MUX2 | 1 ADC pin of your microcontroller, reads last 8 sensors |
| 5 | GND | GND source of your microcontroller |
| 6 | S0 | 1 digital pin of your microcontroller, set first binary digit of the state of both multiplexers *** |
| 7 | S1 | 1 digital pin of your microcontroller, set second binary digit of the state of both multiplexers *** |
| 8 | S2 | 1 digital pin of your microcontroller, set third binary digit of the state of both multiplexers *** |

> ** You can use 5V regulated source (must share ground with the microcontroller) or the 5V pin of your microcontroller if available (check Max current in Specs to avoid damaging the MCU)

> *** Output low means 0, high means 1. If S0 is high, S1 is low and S2 is high, the state would be 101, which is 5 in decimal. See the library files to learn more how to read the sensor bar.

## Specs
| | |
| :---: | :---: |
| Size | 116 mm x 34 mm |
| Weight (estimated) | 7 g |
| Max current (estimated) | 200 mA |
| Compatibility | Any 3.3 V logic MCUs (5 V MCUs need level shifting on S0 to S2) that have 2 ADC pins and 3 digital pins |

## Warnings and recommendations
- You should implement a firmware calibration to sensors since QRE1113GR readings can change between sensors and environmental conditions like lighting can affect the performance.
- The 4.7 kΩ load resistors can be swapped to change the sensitivity.
- The sensor bar doesn't have any reverse-polarity protection on pins 1 and 2
- Although the sensor bar has 2 connectors, both are connected in parallel, so you should only use 1.

## Schematic
![Schematic](assets/schematic-sensor-bar-v1.jpg)

## PCB

### Top view
![PCB top](assets/pcb-sensor-bar-top.png)

### Bottom view
![PCB bottom](assets/pcb-sensor-bar-bottom.png)

## 3D render

### Top view
![3D render](assets/3d-render-sensor-bar-top.png)

### Bottom view
![3D render Bottom](assets/3d-render-sensor-bar-bottom.png)

