# Smart Irrigation System using STM32 Blue Pill

An intelligent irrigation system built around the **STM32F103C8T6 (Blue Pill)** microcontroller that automates water pumping based on soil moisture while also providing manual control and real-time status monitoring on a 16×2 I2C LCD.

The project demonstrates **register-level embedded programming**, GPIO control, ADC interfacing, external interrupts, and I2C communication without relying on high-level libraries.

---

## Features

* Automatic irrigation based on soil moisture level
* Manual Pump ON mode
* Manual Pump OFF mode
* Push-button mode selection using external interrupts (EXTI)
* Real-time status display on a 16×2 I2C LCD
* Soil moisture sensing using ADC
* Pump control through transistor driver circuit
* Software debounce for reliable button operation
* Register-level STM32 programming (without HAL)

---

# System Overview

The system continuously monitors the soil moisture sensor through the STM32 ADC.

Depending on the selected operating mode, the controller either:

* Automatically turns the pump ON/OFF according to soil moisture
* Forces the pump ON manually
* Forces the pump OFF manually

The current operating mode and pump status are displayed on the LCD.

---

# Operating Modes

## 1. AUTO Mode

The controller continuously reads the soil moisture sensor.

* Dry soil → Pump ON
* Wet soil → Pump OFF

This mode minimizes unnecessary water usage while ensuring plants receive adequate irrigation.

---

## 2. Manual ON Mode

The water pump remains ON regardless of the moisture sensor reading.

Useful for:

* Initial watering
* System testing
* Emergency irrigation

---

## 3. Manual OFF Mode

The water pump remains OFF irrespective of sensor readings.

Useful during:

* Maintenance
* Sensor calibration
* Water conservation

---

# Hardware Components

| Component               | Description                             |
| ----------------------- | --------------------------------------- |
| STM32F103C8T6 Blue Pill | Main Microcontroller                    |
| Soil Moisture Sensor    | Measures soil moisture                  |
| 16×2 LCD                | Displays system status                  |
| PCF8574 I2C Backpack    | LCD I2C Interface                       |
| Water Pump              | Irrigation actuator                     |
| 2N2222 NPN Transistor   | Pump driver                             |
| Flyback Diode           | Protects transistor from motor back EMF |
| Push Buttons            | Mode selection                          |
| External Power Supply   | Pump power source                       |

---

# Software Architecture

```text
                +------------------+
                | Soil Moisture    |
                | Sensor           |
                +--------+---------+
                         |
                       ADC Reading
                         |
                  +------+------+
                  | STM32F103   |
                  | Blue Pill   |
                  +------+------+
                         |
         +---------------+---------------+
         |                               |
      LCD Display                  Pump Control
         |                               |
      I2C Interface               GPIO + Transistor
```

---

# Project Structure

```text
Smart-Irrigation-System-STM32/
│
├── Inc/                    # Header files
├── Src/                    # Source files
├── Startup/                # Startup assembly code
├── docs/                   # Documentation
├── images/                 # Project images
├── README.md
├── STM32F103C8TX_FLASH.ld
└── .gitignore
```

---

# Technologies Used

* Embedded C
* STM32F103C8T6
* Register-Level Programming
* ADC
* GPIO
* EXTI Interrupts
* NVIC
* I2C Communication
* LCD Interfacing
* STM32CubeIDE

---

# Working Principle

1. System initializes clocks and peripherals.
2. LCD displays startup information.
3. User selects the operating mode using the push button.
4. In AUTO mode:

   * ADC reads soil moisture.
   * If the reading is below the threshold, the pump turns ON.
   * Otherwise, the pump remains OFF.
5. LCD continuously updates:

   * Current mode
   * Pump status
   * Sensor information

---

# Pin Configuration

| Peripheral    | Purpose               |
| ------------- | --------------------- |
| ADC           | Soil Moisture Sensor  |
| GPIO Output   | Water Pump Control    |
| EXTI          | Mode Selection Button |
| I2C (SCL/SDA) | LCD Interface         |

---

# Future Improvements

* Wi-Fi monitoring using ESP8266/ESP32
* Mobile application for remote control
* Cloud data logging
* Temperature and humidity sensing
* Water level monitoring
* Solar-powered operation
* Scheduling irrigation using RTC
* FreeRTOS implementation
* PID/Fuzzy Logic based irrigation control

---

# Learning Outcomes

This project strengthened my understanding of:

* Register-level STM32 programming
* ADC configuration and sensor interfacing
* External Interrupt (EXTI) programming
* NVIC interrupt management
* GPIO programming
* I2C communication protocol
* LCD interfacing
* Embedded system design
* Hardware debugging
* Embedded firmware development

---

# Repository

This project demonstrates practical implementation of embedded firmware for an automated irrigation application using the STM32 Blue Pill platform. The focus is on reliable hardware interfacing and efficient control logic through low-level programming techniques.

---

# Author

**Pratik Vathare**

Embedded Systems | Firmware Development | IoT | STM32 | Embedded C

---

## If you found this project useful, consider giving the repository a Star!

