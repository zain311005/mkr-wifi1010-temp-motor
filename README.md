# MKR WiFi 1010 Temperature-Controlled Motor System

A student-level IoT project using the **Arduino MKR WiFi 1010** and **MKR ENV Shield** to monitor environmental conditions and control a DC motor with real-time feedback via RGB LEDs and a WiFi web interface.

---

## Project Overview

This project demonstrates the integration of sensors, actuators, and wireless networking on the Arduino MKR WiFi 1010 platform.

The system:
- Reads temperature, humidity, and pressure from the MKR ENV Shield
- Controls a DC motor using PWM
- Uses RGB LEDs to indicate temperature ranges
- Hosts a simple WiFi-based web dashboard
- Provides live data through a JSON API endpoint

---

## Features

### Environmental Monitoring
- Temperature (°C)
- Humidity (%)
- Pressure (kPa)

### Motor Control
- **AUTO Mode:** Motor speed mapped from temperature
- **MANUAL Mode:** Motor speed set via web interface
- **BUTTON Override:** Fixed motor speed when button is pressed

### Visual Feedback (RGB LED)
- Red LED: Temperature > 30°C
- Green LED: Temperature between 10°C and 30°C
- Blue LED: Temperature < 10°C

> RGB LEDs are controlled using `digitalWrite()`.

---

## Tech Stack

- Microcontroller: Arduino MKR WiFi 1010
- Sensor Module: Arduino MKR ENV Shield
- Programming Language: Arduino C++
- Libraries:
  - WiFiNINA
  - Arduino_MKRENV

---

## Project Structure

mkr-wifi1010-temp-motor/
- src/
  - mkr_temp_motor_web.ino
- docs/
- assets/
- README.md
- .gitignore

---

## Installation & Setup

### Requirements
- Arduino MKR WiFi 1010
- MKR ENV Shield
- Arduino IDE
- WiFi Network

### Steps
1. Install required libraries in Arduino IDE:
   - WiFiNINA
   - Arduino_MKRENV
2. Open the `.ino` file from the `src/` folder
3. Update WiFi credentials in the code
4. Upload the sketch to the board
5. Open the Serial Monitor (9600 baud)

---

## Usage

- Observe live sensor readings in the Serial Monitor
- RGB LEDs indicate temperature range
- DC motor speed changes automatically or manually
- Open a browser and navigate to the board's IP address to view the web dashboard

### API Endpoint
`/api/status` — returns system data in JSON format

---

## Learning Outcomes

- Understanding IoT sensor integration
- PWM motor control
- Embedded WiFi communication
- Basic web server implementation
- Real-time system monitoring

---

## License

This project is intended for educational purposes.
