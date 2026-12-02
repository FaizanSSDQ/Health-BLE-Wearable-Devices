# Health, BLE and Wearable Devices

**Firmware and tools for wrist-worn health devices: sensor integration, Bluetooth Low Energy,
low-power design and the desktop software that makes the data visible.**

![Platform](https://img.shields.io/badge/platform-nRF52840-00A9CE?logo=nordicsemiconductor&logoColor=white)
![RTOS](https://img.shields.io/badge/RTOS-Zephyr%20%2F%20nRF%20Connect%20SDK-7929D2)
![BLE](https://img.shields.io/badge/Bluetooth-Low%20Energy-0082FC?logo=bluetooth&logoColor=white)
![Domain](https://img.shields.io/badge/domain-health%20bands%20%C2%B7%20wearables-2f855a)

> 🔒 **Code hidden by the author.** These projects were designed for a health band project. Their
> complete folder structure is published, but every source file shows only its first and last
> two lines. Each project page describes the design, features and
> engineering decisions. Request access at
> **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

---

## Projects

| Project | What it does | Key technology |
|---|---|---|
| [**MotionCore: IMU for HealthBand**](motioncore-imu-healthband) | Motion-sensing engine: 6-axis IMU sampled at up to 1600 Hz with exact sensor timestamps and live integrity counters, plus a desktop monitor with 3D orientation, sensor fusion, motion-event detection (shock, free fall) and calibration | nRF52840 · Zephyr · Bosch BMI270 · sensor FIFO · DMA · Mahony fusion |
| [**SkinSense: Optical Proximity and Wear Detection**](skinsense-optical-wear-detection) | Infrared proximity sensing that detects on-wrist and off-wrist and judges skin contact, controlled and streamed over Bluetooth LE, with hot-plug recovery, distance calibration and a characterisation studio | nRF52840 · Zephyr · BLE GATT · ROHM RPR-0720 · I²C recovery |

## How the pieces fit in a health band

```mermaid
flowchart TB
    subgraph Band["Health band · nRF52840 · Zephyr RTOS"]
        M["MotionCore<br/>orientation · activity · shock / fall"]
        S["SkinSense<br/>on-wrist · contact quality"]
        O["Optical health sensing<br/>heart rate · SpO₂"]
        P["Power management"]
        B["Bluetooth LE"]
        M -->|still enough to measure?| O
        S -->|worn and in contact?| O
        S -->|off wrist: pause sensors| P
        M --> B
        S --> B
        O --> B
    end
    B --> App["Phone / PC<br/>apps and test tools"]
```

The optical health-sensing block is shown for context; the two projects here are MotionCore and
SkinSense. Motion and wear detection are the gatekeepers of every optical health measurement: a reading
is taken only when the band is worn, in good contact with the skin and the wrist is still.

## Skills demonstrated

- **Wearable sensor integration:** IMU and optical proximity sensors over I²C, interrupt-driven
  FIFO handling, run-time analog configuration, calibration
- **Bluetooth Low Energy:** custom GATT services, notifications and writes, MTU negotiation,
  command and streaming protocols
- **Zephyr RTOS / nRF Connect SDK:** devicetree, custom bindings, shell, logging, asynchronous
  drivers, state machines
- **Reliability:** exact timing, explicit loss accounting, bus recovery and hot-plug detection
- **Test tooling:** Python desktop applications with live plots, 3D views, statistics,
  simulators and data recording

## Access

The firmware and tools are available for review on request, for example during an
interview. Email **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

---
## 👤 About the Author

**Faizan Saleem Siddiqui**, Embedded Firmware Engineer | Visiting Faculty | Research Scholar

Electronics engineer with 2+ years of experience in embedded systems and firmware development.
I build firmware for **BLE wearables** and **Bluetooth TWS audio devices** on Nordic nRF52 (Zephyr /
nRF Connect SDK), including **secure OTA updates (MCUboot, signed images)**, **low-power battery
management** and **charging-case firmware**. My background also covers STM32 and ESP32 with
FreeRTOS, real-time data acquisition, digital signal processing, industrial IoT, and Python tooling
for data, automation and machine learning.

- 🎓 MS Electronics, Quaid-i-Azam University, Islamabad (BS Electronics: 1st position, merit scholar)
- 🧑‍🏫 Visiting Faculty Member, Quaid-i-Azam University: teaching Real-Time Systems (STM32, FreeRTOS),
  Microcontroller Interfacing (ESP32) and AI/ML on Embedded Devices (TinyML)
- 🔬 Former Research Assistant, Autonomous Vehicle Engineering (COMSIP Lab, QAU)
- 🌍 Open to embedded / firmware engineering opportunities worldwide

[![LinkedIn](https://img.shields.io/badge/LinkedIn-Faizan%20Saleem%20Siddiqui-0A66C2?logo=linkedin&logoColor=white)](https://www.linkedin.com/in/faizan-saleem-siddiqui-4411bb247/)
[![GitHub](https://img.shields.io/badge/GitHub-FaizanSSDQ-181717?logo=github&logoColor=white)](https://github.com/FaizanSSDQ)
[![Email](https://img.shields.io/badge/Email-faizansaleemsdq%40yahoo.com-6001D2?logo=yahoo&logoColor=white)](mailto:faizansaleemsdq@yahoo.com)

<p align="center">
  <a href="https://faizanssdq.github.io"><img src="https://img.shields.io/badge/Visit%20My%20Website-faizanssdq.github.io-E2BD55?style=for-the-badge&logo=googlechrome&logoColor=white&labelColor=232326" alt="Visit My Website" height="42"></a>
</p>

© Faizan Saleem Siddiqui. All rights reserved. The source code of these projects is not published.
