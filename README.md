<div align="center">

# VIGIL

### Verified Identity Gate with Integrated Logging

**An automated RFID smart access checkpoint with real-time telemetry, event logging and visualization.**

<br>
<div align="center">
  <img src="images/vigil-prototype.jpg" width="850" alt="VIGIL Smart Access Checkpoint">
</div>
<br>

![ESP32-S3](https://img.shields.io/badge/Controller-ESP32--S3-blue)
![C++](https://img.shields.io/badge/Firmware-C%2B%2B-orange)
![Python](https://img.shields.io/badge/Software-Python-yellow)
![RFID](https://img.shields.io/badge/Authentication-RFID-green)
![Status](https://img.shields.io/badge/Status-Completed-success)

</div>

---

## Overview

VIGIL is an automated RFID-based access-control checkpoint developed using the Freenove Control Board V5 (ESP32-S3).

The system integrates ultrasonic proximity detection, RFID credential authentication, servo-actuated gate control, and audiovisual feedback to regulate physical access.

Beyond conventional access control, VIGIL implements a hardware-to-software telemetry pipeline. System events are transmitted as structured JSON messages over USB Serial to a Python application, which records timestamped events in CSV format and generates visual summaries of access activity.

The entire system operates locally without cloud dependencies or external databases.

## Demonstration

<!-- Add demonstration video link here -->

**Coming soon.**

## Key Features

- RFID-based credential authentication.
- Ultrasonic proximity-triggered activation.
- Automated servo-controlled access gate.
- LCD-based user interaction.
- Visual and audible access notifications.
- Unauthorized access detection.
- Inactivity timeout monitoring.
- Persistent authentication prompt after failed attempts.
- Real-time JSON telemetry over USB Serial.
- Timestamped CSV event logging.
- Automated event visualization using Matplotlib.
- Fully local operation without cloud dependencies.

## System Architecture

VIGIL comprises two interconnected subsystems.

### 1. Embedded Control System

Implemented in C++ using the Arduino framework.

The ESP32-S3 handles:

- Ultrasonic proximity detection.
- RFID credential scanning and verification.
- LCD interface management.
- Servo-controlled gate actuation.
- LED and buzzer notifications.
- System-state management.
- JSON telemetry transmission.

### 2. Telemetry and Logging System

Implemented in Python.

The companion application handles:

- USB Serial communication.
- JSON event reception and parsing.
- Timestamp generation.
- CSV event recording.
- Access-event summary visualization.

### Data Pipeline

```text
        Physical Interaction
                 |
                 v
         Ultrasonic Sensor
                 |
                 v
          ESP32-S3 Control
                 |
          RFID Authentication
                 |
                 v
          Access Management
                 |
          JSON Serial Events
                 |
                 v
          Python Logger
                 |
          +------+------+
          |             |
          v             v
      CSV Records    Matplotlib
                         |
                         v
                  Summary Chart
```

## Hardware Components

| Component | Model / Specification | Function |
|---|---|---|
| Microcontroller | Freenove Control Board V5 (ESP32-S3) | Main controller |
| RFID Reader | MFRC522 | Credential authentication |
| Ultrasonic Sensor | HC-SR04 | Proximity detection |
| LCD | 1602 I2C (0x27) | User interface |
| Servo Motor | SG90 | Gate actuation |
| Green LED | Standard LED | Access granted indication |
| Red LED | Standard LED | Access denied indication |
| Buzzer | Passive buzzer | Audible notifications |
| Resistors | 220Ω | LED current limiting |

## Circuit Connections

The following schematic illustrates the prototype's hardware interconnections.

<img src="images/circuit-schematic.webp" width="100%" alt="VIGIL circuit schematic">

### GPIO Pin Configuration

| Component | Signal | Board Connection |
|---|---|---|
| LCD | SDA | A4 |
| LCD | SCL | A5 |
| HC-SR04 | TRIG | D5 |
| HC-SR04 | ECHO | D6 |
| SG90 | PWM | D9 |
| MFRC522 | RST | D8 |
| MFRC522 | SDA / SS | D10 |
| MFRC522 | MOSI | D11 |
| MFRC522 | MISO | D12 |
| MFRC522 | SCK | D13 |
| Green LED | Anode (+) | D2 |
| Red LED | Anode (+) | D3 |
| Passive Buzzer | Positive (+) | D4 |

The MFRC522 operates at 3.3V. The LCD and ultrasonic sensor are supplied from the 5V rail.

**Electrical consideration:** The HC-SR04 ECHO output is nominally 5V, whereas ESP32-S3 GPIOs are not 5V tolerant. The prototype uses a direct ECHO connection to D6; a voltage divider or appropriate level-shifting interface is recommended to protect the microcontroller.

## Operating Principle

VIGIL operates through a proximity-triggered authentication workflow.

1. **Standby:** The ultrasonic sensor continuously monitors the surrounding area.
2. **Proximity Detection:** When a subject approaches within approximately 30 cm, the system activates the authentication interface.
3. **Credential Request:** The LCD prompts the subject to scan an RFID credential.
4. **Authentication:** The MFRC522 reads the presented RFID UID and compares it against the authorised credential.
5. **Access Granted:** Valid credentials activate the servo-controlled gate for four seconds. A green LED and audible chime indicate successful authentication.
6. **Access Denied:** Invalid credentials trigger a red LED and buzzer alert.
7. **Inactivity Timeout:** If no valid credential is presented within eight seconds, the system triggers an alert.
8. **Return to Authentication:** Following an unsuccessful attempt, the system returns to the authentication prompt rather than silently resetting to standby.

Following successful authentication, the gate closes and the system returns to standby.

## Telemetry and Event Logging

A major component of VIGIL is its integration of embedded control with external event monitoring.

The ESP32-S3 transmits state-change events as JSON-formatted messages over USB Serial at 115200 baud.

A Python application receives these messages, processes the JSON data, attaches timestamps and records the events in CSV format.

Upon termination, the logger generates a bar chart summarising recorded access activity.

### Data Outputs

| Output | Description |
|---|---|
| CSV event log | Timestamped records of system events |
| Access summary chart | Visual representation of recorded access activity |

The logging pipeline operates entirely locally, requiring only a USB connection and a computer running the Python application.

## Software Stack

### Firmware

- C++
- Arduino IDE
- SPI
- Wire
- MFRC522
- LiquidCrystal_I2C
- Servo

### Telemetry and Data Processing

- Python 3
- PySerial
- Matplotlib
- JSON
- CSV
- Datetime
- Collections

## Repository Structure

```text
VIGIL-RFID-Access-Control/
│
├── firmware/
│   └── vigil.cpp
│
├── software/
│   └── logger.py
│
├── documentation/
│
├── images/
│   └── circuit-schematic.jpeg
│   └──vigil-prototype.jpg
│   └──access-summary.jpeg
│
└── README.md
```

## Installation and Usage

### 1. Firmware Setup

Open `firmware/vigil.ino` in the Arduino IDE.

Install the required libraries:

- MFRC522
- LiquidCrystal_I2C
- Servo

Select the appropriate ESP32-S3 board configuration and upload the firmware.

### 2. Python Dependencies

Install Python 3, then install the required packages:

```bash
pip install pyserial matplotlib
```

### 3. Run the Logger

Connect the ESP32-S3 to your computer through USB.

Execute:

```bash
python software/logger.py
```

Ensure the serial port configured in the Python script matches the connected ESP32-S3.

The logger will begin receiving telemetry and recording events.

Press `Ctrl+C` to terminate logging and generate the event summary chart.

## Limitations

- Credential authentication currently relies on a predefined RFID card UID.
- The prototype is intended for educational and experimental purposes rather than production security deployment.
- Telemetry collection requires a USB-connected computer running the Python logger.
- The prototype's direct HC-SR04 ECHO connection requires electrical correction before continued use.
- RFID UID-based authentication alone does not provide strong credential security.

## Future Improvements

- Multiple authorised credential management.
- More robust authentication mechanisms.
- Persistent event storage and historical querying.
- Network-enabled remote monitoring.
- Enhanced telemetry analytics.
- Improved physical gate design.

## Author

**Oladibu Abdulqoyyum Opeyemi**

Mechatronics Engineering | Embedded Systems | Robotics

[GitHub](https://github.com/opeyemioladibu-eng)

---

<div align="center">

**VIGIL — Making embedded access systems observable.**

</div>
