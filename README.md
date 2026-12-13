# B.R.E.A.C.H.
### Blockage Recognition & Early Alerting for City Hydro-networks

An ESP32-based prototype for monitoring water levels in urban drainage systems and identifying potential blockages through comparative sensor measurements.

## 1. Project Overview

B.R.E.A.C.H. is an engineering prototype designed to explore how embedded electronics, sensors and cloud-based software can be used to monitor urban drainage infrastructure.

The system uses two ultrasonic sensors to measure water levels at different points in a drainage channel. By comparing upstream and downstream measurements, the prototype identifies conditions that may indicate a possible blockage.

The recognised system status is displayed using LED indicators, while sensor measurements and system information are transmitted to Firebase Realtime Database.

## 2. Problem Statement

Blockages in urban drainage networks can restrict water flow and contribute to water accumulation and local flooding.

B.R.E.A.C.H. investigates a prototype approach to monitoring differences in water levels across a drainage section, with the aim of identifying unusual conditions at an early stage.

## 3. System Architecture

The prototype consists of four main components:

1. **Sensing:** Two ultrasonic sensors measure water-surface distances at upstream and downstream locations.
2. **Processing:** An ESP32 microcontroller converts measurements into water-depth values and compares them.
3. **Indication:** LEDs provide visual indications of the recognised system status.
4. **Cloud monitoring:** Firebase Realtime Database stores the sensor readings and system information. A web dashboard presents monitoring information.

## 4. Hardware Components

- ESP32 development board
- Two ultrasonic distance sensors
- Red, yellow, green and white LEDs
- Connecting wires
- Breadboard and supporting electronic components

## 5. Software and Technologies

| Technology | Purpose |
|---|---|
| C++ | ESP32 firmware |
| Arduino IDE | Firmware development and uploading |
| HTML | Dashboard structure |
| CSS | Dashboard styling |
| JavaScript | Dashboard functionality |
| Firebase Realtime Database | Cloud data storage |
| Visual Studio Code | Web development |

## 6. Working Principle

Each ultrasonic sensor measures the distance between its position and the water surface.

A reference sensor height of 13 cm is used to calculate water depth:

Water Depth = 13 cm − Measured Distance

The ESP32 then calculates the difference between upstream and downstream water depths:

Depth Difference = Upstream Depth − Downstream Depth

The calculated difference is evaluated against predefined thresholds to identify different operating conditions.

## 7. Status Recognition Algorithm

The prototype uses the following classification logic:

| Condition | Recognised Status |
|---|---|
| Either sensor reading is invalid | Sensor Error |
| Difference ≥ 3 cm | Critical |
| Difference ≥ 1.5 cm | Warning |
| Difference > 0.5 cm | Need to Monitor |
| Difference between 0 and 0.5 cm | Normal |

The corresponding LED indicators provide a visual representation of the recognised status.

## 8. Cloud Integration

Firebase Realtime Database is used to store measurements collected by the ESP32.

The prototype uses separate data paths for upstream and downstream water-depth readings, allowing the measurements to be accessed by the monitoring dashboard.

## 9. Web Dashboard

A web-based dashboard was developed to present system information and sensor measurements.

It provides a visual interface for observing upstream and downstream water levels and the recognised system condition.

## 10. Project Documentation and Evidence

The repository includes the project's source code, engineering documentation, hardware photographs, dashboard screenshots and supporting materials.

