# Smart Blind System 🌱

**An IoT-Based Smart Blind System Using ESP32, DHT11, and DC Water Pump**

Developed by **Mohammad Angger Laksono**  
Electrical Engineering – Universitas Jember

---

## 1. Project Overview

Smart Blind is an intelligent curtain system designed to support automated environmental control using an ESP32 microcontroller.

The system integrates a DHT11 temperature and humidity sensor with a relay-controlled 9V DC water pump. Environmental data is processed by the ESP32 to support automatic operation of the system.

This project explores the application of embedded systems, sensor integration, electronic control, and automation in developing smart environmental technology.

## 2. Project Objectives

- Develop an ESP32-based automated control system.
- Monitor environmental temperature and humidity using DHT11.
- Control a DC water pump through a relay module.
- Implement sensor-based automation.
- Apply programming and electronic circuit integration.

## 3. Hardware Components

| Component | Function |
|---|---|
| ESP32 DevKit V1 (30 Pin) | Main microcontroller |
| DHT11 | Temperature and humidity sensor |
| 5V Relay Module | Pump switching control |
| DC Water Pump 9V | Water circulation |
| 9V Battery | Pump power supply |
| Jumper Wires | Electrical connections |

## 4. Wiring Diagram

The following diagram illustrates the hardware connections between the ESP32, DHT11 sensor, relay module, and 9V DC water pump.

![Smart Blind Wiring Diagram](hardware/wiring-diagram.png)

## 5. Pin Configuration

### A. DHT11 to ESP32

| DHT11 Pin | ESP32 Pin |
|---|---|
| VCC (+) | 3V3 |
| DATA (OUT) | GPIO 4 |
| GND (-) | GND |

### B. Relay Module to ESP32

| Relay Pin | ESP32 Pin |
|---|---|
| VCC | 5V / VIN |
| GND | GND |
| IN2 | GPIO 5 |

### C. Battery to Relay to Water Pump

| Connection | Destination |
|---|---|
| Battery 9V (+) | COM Relay |
| NO Relay | Pump Red (+) |
| Battery 9V (-) | Pump Black (-) |

The relay controls the connection between the battery and the water pump.

## 6. System Working Principle

1. The DHT11 sensor measures environmental temperature and humidity.
2. The ESP32 reads and processes the sensor data.
3. The ESP32 evaluates the environmental conditions based on the programmed threshold.
4. The relay module receives a control signal from GPIO 5.
5. The relay switches the 9V DC water pump ON or OFF according to the control logic.

## 7. Software and Development Tools

- Arduino IDE
- ESP32 Board Package
- DHT Sensor Library
- Embedded C/C++
- GitHub

## 8. Repository Structure

```text
Smart-Blind-ESP32/
│
├── src/
│   └── SmartBlind.ino
│
├── hardware/
│   └── wiring-diagram.png
│
├── docs/
│   └── project-documentation.pdf
│
└── README.md
```

## 9. Project Applications

This project demonstrates the potential integration of embedded systems and environmental monitoring in smart curtain applications.

It also provides practical experience in:
- Microcontroller programming
- Sensor data acquisition
- Relay-based actuator control
- Electronic hardware integration
- Automation system development

## 10. Author

**Mohammad Angger Laksono**

Electrical Engineering Student  
Universitas Jember

GitHub: [RDmaxBF](https://github.com/RDmaxBF)

---

*Learning, Building, and Innovating Through Electrical Engineering.*
