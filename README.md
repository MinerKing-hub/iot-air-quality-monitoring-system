# iot-air-quality-monitoring-system
# Air Quality Monitoring System (IoT Capstone)

Real-time IoT Air Quality Monitoring System built for the **SkillOrbit IoT & Robotics Capstone Project** using ESP32, MQ-135, DHT22, 16x2 I2C LCD, and ThingSpeak.

## Features
- Live measurement of Gas/AQI (MQ-135), Temperature, and Humidity (DHT22)
- Local 16x2 I2C LCD status readout
- Real-time cloud dashboard via ThingSpeak (20s update interval)
- Tiered threshold alerts (LED & active buzzer for poor air quality)
- Historical data storage & CSV export

## Hardware Connections
| Component | Pin | ESP32 Pin |
| :--- | :--- | :--- |
| MQ-135 | A0 | GPIO 34 |
| DHT22 | DATA | GPIO 4 |
| 16x2 I2C LCD | SDA / SCL | GPIO 21 / GPIO 22 |
| Buzzer | (+) | GPIO 25 |
| Alert LED | Anode | GPIO 26 (via 220Ω) |

## Setup
1. Open `firmware/air_quality_monitor.ino` in Arduino IDE.
2. Install libraries: `DHT sensor library`, `LiquidCrystal_I2C`, `ThingSpeak`.
3. Update `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, `channelID`, and `writeAPIKey`.
4. Select **ESP32 Dev Module** and upload.

## Deliverables
- Circuit Diagram: `/docs/circuit_diagram.png`
- Project Report: `/docs/Project_Report.pdf`
- PPT Slides: `/docs/Presentation.pptx`
- Dashboard Screenshots: `/screenshots/`
