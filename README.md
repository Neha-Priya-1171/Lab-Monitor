# DIY Lab Monitor 

A simple IoT project that monitors lab conditions using an ESP8266 and the DHT11 sensor. This project demonstrates sensor interfacing, UART debugging, and cloud integration via HTTP APIs.

## Features
- **Real-time Monitoring:** Reads temperature and humidity every 5 seconds.
- **Serial Logging:** Local debugging via UART (Serial Monitor).
- **Cloud Analytics:** Data is pushed to ThingSpeak for historical graphing.

## Hardware Components
- NodeMCU 0.9 (ESP8266)
- DHT11 Temperature & Humidity Sensor
- Jumper Wires & Breadboard

## Circuit Connections
| DHT11 Pin | NodeMCU Pin | Function |
| :--- | :--- | :--- |
| VCC | 3V | Power (3.3V) |
| GND | GND | Ground |
| Data | D4 (GPIO 2) | Serial Data |

## Installation & Setup
1. **PlatformIO:** Open this project in VS Code with the PlatformIO extension.
2. **Libraries:** Ensure `adafruit/DHT sensor library` is in your `platformio.ini`.
3. **ThingSpeak:** - Create a channel on [ThingSpeak](https://thingspeak.com/).
   - Copy your **Write API Key**.
   - Update the `apiKey` variable in `src/main.cpp`.

## Usage
Upload the code to your NodeMCU and open the Serial Monitor at `115200` baud. Your data will appear locally and on your ThingSpeak dashboard.
