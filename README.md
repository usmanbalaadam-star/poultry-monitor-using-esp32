# 🐔 Poultry Farm Temperature Monitor

Low-cost IoT solution for Nigerian poultry farmers to prevent bird deaths from heat stress.

## Problem
Poultry farmers lose birds daily due to high temperatures. Most monitoring solutions require internet and expensive hardware.

## Solution
- ESP32 + DHT11 sensor ($5 total cost)
- Custom web dashboard (works offline via WiFi hotspot)
- Real-time temperature alerts
- No internet required
- No monthly fees

## Hardware
- ESP32 DevKit
- DHT11 Temperature/Humidity Sensor
- Breadboard & Jumper Wires

## Features
- 📊 Real-time dashboard on any phone
- 🚨 Visual alerts when temperature > 32°C
- 🔴 Critical alert when > 35°C
- 📡 Works completely offline
- 💰 Under $5 build cost

## Dashboard Screenshot
![Dashboard](screenshot-dashboard.png)

## How to Use
1. Wire DHT11 to ESP32 (GPIO4)
2. Flash the code
3. Connect to "PoultryMonitor" WiFi
4. Open browser → http://192.168.4.1

## Contact
Open for freelance IoT and embedded systems projects.
- LinkedIn:[ [Your LinkedIn URL]](https://www.linkedin.com/in/usman-bala-adam-02b729416?utm_source=share_via&utm_content=profile&utm_medium=member_android)
- Email: usmanbalaadam@gmail.com

## License
MIT - Free to use and modify
