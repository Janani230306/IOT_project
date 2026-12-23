# IOT_project
Sensor in Industry Machine such as Temperature, Humidity, Vibration. To Check the Machine Load, Health Score and Status of the Machine
# Industrial IoT Monitoring System Using ESP32

## Project Overview

The **Industrial IoT Monitoring System** is an IoT-based project designed to monitor machine operating conditions and identify abnormal situations using sensors connected to an ESP32 microcontroller.

The system continuously monitors temperature, machine load, vibration and sensor temperature. When an abnormal condition is detected, it identifies the problem and provides recommended actions to help the operator understand what needs attention.

An LED indicates abnormal conditions, while a buzzer activates when two or more conditions become abnormal. An OLED display provides real-time sensor readings, machine health information and recommended actions.

## Objectives

- Monitor machine operating conditions in real time.
- Detect abnormal temperature, load and vibration.
- Calculate a machine health score.
- Identify the exact abnormal parameter.
- Provide recommended actions for detected problems.
- Alert users through an LED and buzzer.
- Display monitoring information using an OLED display.

## Components Used

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| DHT22 | Temperature and humidity monitoring |
| MPU6050 | Acceleration, vibration estimation and internal temperature |
| Potentiometer | Simulated machine load |
| OLED Display (SSD1306) | Display sensor readings and alerts |
| LED | Visual warning indicator |
| Buzzer | Audible warning indicator |
| 220Ω Resistor | LED current limiting |

## Technologies Used

- Arduino IDE
- Embedded C++
- ESP32
- Wokwi Simulator
- DHT Sensor Library
- Adafruit MPU6050 Library
- Adafruit GFX Library
- Adafruit SSD1306 Library

## Circuit Connections

| Component | ESP32 Pin |
|---|---|
| DHT22 Data | GPIO 4 |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| Potentiometer Signal | GPIO 34 |
| LED | GPIO 25 |
| Buzzer | GPIO 26 |
| Sensor and OLED VCC | 3.3V |
| Sensor and OLED GND | GND |

## System Features

### 1. Real-Time Sensor Monitoring

The system reads:
- Temperature from DHT22.
- Humidity from DHT22.
- Simulated machine load from the potentiometer.
- Acceleration data from MPU6050.
- MPU6050 internal temperature.

### 2. Vibration Monitoring

The MPU6050 measures acceleration along three axes. The program calculates acceleration magnitude and estimates vibration using its deviation from gravitational acceleration.

Multiple readings are averaged to reduce short-term fluctuations.

### 3. Machine Health Score

A weighted health score is calculated using the sensor readings.

| Parameter | Weight |
|---|---:|
| DHT22 Temperature | 25% |
| Vibration | 35% |
| Machine Load | 25% |
| MPU6050 Temperature | 15% |

Machine status:
- 80–100%: NORMAL
- 50–79.99%: WARNING
- Below 50%: CRITICAL

### 4. Abnormal Condition Detection

The system checks four monitoring conditions.

| Parameter | Threshold | Abnormal condition |
|---|---:|---|
| DHT22 Temperature | 75°C | Above 75°C |
| Machine Load | 85% | Above 85% |
| Vibration | 5.0 m/s² | Above 5.0 m/s² |
| MPU6050 Temperature | 70°C | Above 70°C |

These are demonstration thresholds and should be adjusted according to actual machine specifications before real-world use.

### 5. Automatic Alert System

- If all parameters are normal, the LED and buzzer remain OFF.
- If one parameter becomes abnormal, the LED turns ON.
- If two or more parameters become abnormal, both LED and buzzer turn ON.

### 6. Recommended Actions

The system identifies the abnormal condition and displays suggested actions.

| Detected Problem | Recommended Action |
|---|---|
| High Temperature | Check cooling and airflow |
| High Machine Load | Reduce machine load |
| High Vibration | Check bearings and alignment |
| High MPU6050 Temperature | Inspect sensor heating and wiring |

### 7. OLED Display

The OLED display shows:
- Temperature
- Humidity (Serial Monitor)
- Machine load
- Vibration
- MPU6050 temperature
- Machine health score
- Number of abnormal conditions
- Problem identification
- Recommended actions

## Working Principle

1. The ESP32 initializes all connected sensors and output components.
2. Sensor readings are collected continuously.
3. Vibration is estimated using MPU6050 acceleration readings.
4. Multiple vibration readings are averaged.
5. The machine health score is calculated.
6. Each parameter is compared with its predefined threshold.
7. Abnormal conditions are identified.
8. The LED and buzzer respond according to the number of abnormal conditions.
9. The OLED and Serial Monitor display sensor readings and recommended actions.

## Installation and Setup

1. Install Arduino IDE.
2. Connect or open the ESP32 project in Wokwi.
3. Install the required Arduino libraries:
   - DHT sensor library
   - Adafruit MPU6050
   - Adafruit Unified Sensor
   - Adafruit GFX Library
   - Adafruit SSD1306
4. Open the Arduino source code.
5. Select the ESP32 board.
6. Upload the code or start the Wokwi simulation.
7. Open the Serial Monitor at 115200 baud.
8. Change the sensor values to test normal and abnormal conditions.

## Expected Output

**Normal Condition**
- Machine status: NORMAL
- LED: OFF
- Buzzer: OFF

**One Abnormal Condition**
- Machine status: WARNING or CRITICAL according to health score
- LED: ON
- Buzzer: OFF
- Problem and recommended action displayed.

**Two or More Abnormal Conditions**
- LED: ON
- Buzzer: ON
- All detected problems and recommended actions displayed.

## Project Limitations

- The potentiometer represents simulated machine load rather than actual electrical or mechanical load.
- MPU6050 vibration estimation is a basic acceleration-based calculation, not calibrated vibration RMS.
- The MPU6050 temperature measures the sensor chip temperature, not the machine temperature.
- The threshold values are intended for project demonstration and require machine-specific validation.

## Future Enhancements

- Integration of actual current and load sensors.
- Improved vibration analysis using RMS and frequency-domain techniques.
- Cloud-based data storage and monitoring.
- Web-based real-time dashboard.
- Historical data analysis.
- Predictive maintenance using machine learning.
- Mobile notifications for critical conditions.

## Conclusion

The Industrial IoT Monitoring System demonstrates how an ESP32 and multiple sensors can be used to monitor machine conditions, detect abnormalities and provide recommended actions.

The project combines sensor monitoring, health score calculation and alert mechanisms to support early identification of potential machine problems.

## Author

**Janani A**

## Project Type

Industrial IoT | Embedded Systems | Machine Condition Monitoring | Predictive Maintenance
