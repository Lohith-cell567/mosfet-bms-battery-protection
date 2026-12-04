# MOSFET-Based Solid-State Battery Protection & Switching Circuit

## 📌 Project Overview

A college electronics project demonstrating MOSFET-based solid-state switching for battery protection in a 3-cell lithium-ion Battery Management System (BMS).

The system detects simulated fault conditions and controls the MOSFET switching stage to disconnect the battery path and provide LED and buzzer fault indications.

## 🎯 Why I Built This Project

The main goal was to understand how a BMS can go beyond monitoring and take action during abnormal conditions.

The project demonstrates the basic protection sequence:

**Detect → Decide → MOSFET Switch → Fault Indication → Clear Fault**

## ⚡ Why MOSFET?

Sensors are used to detect or measure battery conditions, while a MOSFET can act as the electronic switching element.

Using a MOSFET allows the battery path to be controlled electronically without relying on a mechanical relay for the switching stage.

## 🔧 Main Components

- 3 × 18650 Li-ion cells
- 3-cell BMS protection board
- MOSFET switching stage
- Arduino Uno
- LED indicator
- Buzzer
- Resistors
- Connecting wires

## 🚀 Key Features

- Battery protection concept demonstration
- MOSFET-based electronic switching
- Arduino-based control
- Fault detection and fault injection
- LED and buzzer fault indication
- Serial Monitor status and control
- Fault clear/reset functionality

## 🧪 Challenges Faced

During development, I faced several hardware and software challenges, including:

- MOSFET terminal identification
- Wiring and loose-connection issues
- MOSFET ON/OFF switching troubleshooting
- LED and buzzer behavior
- Voltage measurements and testing
- Integrating Arduino control with the hardware
- Debugging unexpected circuit behavior

The project required repeated testing, measurement and troubleshooting to get the complete system working correctly.

## 📚 What I Learned

- MOSFET switching fundamentals
- Basic BMS concepts
- Arduino programming
- Embedded system control
- Battery protection concepts
- Hardware debugging and testing
- Fault-handling logic
- Hardware-software integration

## 📂 Project Files

- `ssdproject.ino` – Arduino control program

## 🔮 Future Improvements

Possible future improvements include:

- Real-time voltage monitoring
- Current sensing
- Temperature monitoring
- Automatic fault detection
- Improved MOSFET gate driving
- PCB implementation
- More advanced BMS protection logic

## 👨‍💻 Author

**Lohith**

Electronics & Embedded Systems Enthusiast

## 📸 Project Gallery

### 1. Complete Hardware Setup
![Project Setup](Images/WhatsApp%20Image%202026-12-04%20at%2016.13.49.jpeg)

### 2. Working Demonstration
![Working Demo](Images/WhatsApp%20Image%202026-12-04%20at%2016.14.58.jpeg)

### 3. BMS Protection System Diagram
![Circuit Diagram](Images/WhatsApp%20Image%202026-12-04%20at%2016.14.58%20(1).jpeg)


## 🎥 Project Demonstration

▶️ **[Watch the Full Project Demonstration on YouTube](https://youtu.be/WrkKyKLdidA)**

The video demonstrates the working MOSFET-based battery protection and switching system, including Arduino control, fault indication, and MOSFET switching.
