
# ⚡ ESP32 | Network-Aware Smart Sensor System

### *Sense. Connect. Buffer. Recover.*

An embedded system project that keeps sensor data flowing — even during network interruptions.

## 🚀 Project Overview

This project implements a network-connected environmental monitoring system using ESP32 and a DHT22 sensor.

Temperature and humidity readings are collected and transmitted to an MQTT broker over Wi-Fi. When connectivity is interrupted, sensor readings are temporarily stored in an offline buffer and automatically transmitted after reconnection.

## ✨ Key Features

- 🌡️ Real-time temperature monitoring
- 💧 Humidity data acquisition
- 📡 ESP32 Wi-Fi connectivity
- 🔗 MQTT-based communication
- 📦 Offline sensor data buffering
- 🔄 Automatic network reconnection
- 📤 Buffered data recovery and publishing

## 🧰 Components & Technologies

| Category | Technology |
|---|---|
| Microcontroller | ESP32 DevKit |
| Sensor | DHT22 |
| Programming | Arduino C++ |
| Communication | Wi-Fi, MQTT |
| MQTT Broker | HiveMQ |
| Simulation | Wokwi |

## 🔌 Circuit Connections

| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| SDA | GPIO 15 |
| GND | GND |

## ⚙️ System Workflow

1. **Sensing:** DHT22 measures temperature and humidity.
2. **Processing:** ESP32 reads and formats sensor data.
3. **Communication:** Readings are published using MQTT.
4. **Offline Handling:** Data is stored in a buffer during network interruption.
5. **Recovery:** ESP32 reconnects and sends stored readings.

## 🔬 Live Simulation

Explore the project in Wokwi:

👉 https://wokwi.com/projects/484175981404253185

## 📊 Simulation Results

Successfully tested in Wokwi:

- MQTT Connected!
- Data Published!
- Data stored offline
- Offline data sent!
- ALL OFFLINE DATA SENT!

## 🧠 Skills Demonstrated

- ESP32 Microcontroller Programming
- DHT22 Sensor Interfacing
- Embedded C++
- Wi-Fi Connectivity
- MQTT Protocol
- Reconnection Logic
- Offline Data Buffering
- Embedded System Debugging

## 🎯 Project Objective

To understand how embedded devices maintain reliable sensor-data communication during temporary network failures.

## 👩‍💻 Project Domain

**Embedded Systems | Sensor Interfacing | Network Communication**

---

### ⚡ Built with curiosity. Engineered for connectivity. Designed for reliability.
