# Health, BLE and Wearable Devices

**Firmware, signal processing and tools for body-worn health devices: biopotential (ECG)
acquisition, motion sensing, wear detection, Bluetooth Low Energy streaming and the algorithms
that turn raw sensor data into heart rate and orientation.**

![Platform](https://img.shields.io/badge/platform-nRF52840-00A9CE?logo=nordicsemiconductor&logoColor=white)
![RTOS](https://img.shields.io/badge/RTOS-Zephyr%20%2F%20nRF%20Connect%20SDK-7929D2)
![BLE](https://img.shields.io/badge/Bluetooth-Low%20Energy-0082FC?logo=bluetooth&logoColor=white)
![AFE](https://img.shields.io/badge/biopotential-TI%20AFE1594%20ECG%20AFE-CC0000)
![MATLAB](https://img.shields.io/badge/DSP-MATLAB%20%2F%20Octave-0076A8?logo=mathworks&logoColor=white)
![Domain](https://img.shields.io/badge/domain-health%20bands%20%C2%B7%20wearables-2f855a)

> 🔒 **Firmware code hidden by the author.** The three firmware projects publish their complete
> folder structure, documentation and figures, while every source file shows only part of its
> lines. The MATLAB projects are published in full. Request access to the firmware at
> **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

---

## Firmware projects

| Project | What it does | Key technology |
|---|---|---|
| [**Wearable Biopotential (ECG) Data Acquisition and BLE Transmission**](ecg-biopotential-ble-acquisition) | 4-channel, 24-bit biopotential front end (ECG leads I, II, III, chest patch, EMG) read through its FIFO with checksum and timestamp checks, streamed over Bluetooth LE in 514-byte frames with electrode contact, battery and link health; 16-byte status frames while the electrodes are off; ASCII command set; Python receiver | nRF52840 · Zephyr · TI AFE1594 (AFE159RP4) · SPI + EasyDMA · BLE 2M PHY, MTU 517 · CRC-8 |
| [**IMU Motion Sensing for a Health Band**](imu-motion-sensing-bmi270) | 6-axis IMU sampled at up to 1600 Hz with exact sensor timestamps and live integrity counters, plus a desktop monitor with 3D orientation, sensor fusion, motion-event detection (shock, free fall) and calibration | nRF52840 · Zephyr · Bosch BMI270 · sensor FIFO · DMA · Mahony fusion |
| [**Optical Wear Detection for a Health Band**](optical-wear-detection-rpr0720) | Infrared proximity sensing that detects on-wrist and off-wrist and judges skin contact, controlled and streamed over Bluetooth LE, with hot-plug recovery, distance calibration and a characterisation studio | nRF52840 · Zephyr · BLE GATT · ROHM RPR-0720 · I²C recovery |

## Signal processing (MATLAB, full code)

| Project | What it does | Tests |
|---|---|---|
| [**Wrist PPG heart-rate estimator**](matlab-health-dsp/ppg-heart-rate-estimator) | Heart rate from wrist PPG by peaks and by a tracked spectral estimate; the motion artefact removed with an accelerometer-fed NLMS filter: 47.5 bpm error without it, 0.1 bpm with it | 12 |
| [**IMU orientation fusion and fall detection**](matlab-health-dsp/imu-orientation-fusion) | Complementary, Mahony and Madgwick filters against exact ground truth (Mahony 1.05° tilt RMS); free fall → impact → stillness fall detection | 16 |
| [**Bluetooth LE 1M PHY simulator**](matlab-health-dsp/ble-gfsk-modem) | GFSK modem, packet format with CRC-24 and whitening, synchronisation, carrier-offset removal: 0.1 % BER at 11.6 dB Eb/N0 | 23 |

<p align="center">
  <img src="ecg-biopotential-ble-acquisition/docs/img/system.png" alt="Biopotential acquisition and BLE transmission" width="100%">
</p>
<p align="center">
  <img src="imu-motion-sensing-bmi270/docs/monitor-3d-orientation.png" alt="IMU monitor: live 3D orientation" width="49%">
  <img src="matlab-health-dsp/ppg-heart-rate-estimator/docs/hr_tracks.png" alt="PPG heart rate with motion-artefact removal" width="49%">
</p>

## How the pieces fit in a health wearable

```mermaid
flowchart TB
    subgraph Device["Wearable · nRF52840 · Zephyr RTOS"]
        E["Biopotential front end<br/>ECG · EMG · lead-off"]
        M["IMU motion sensing<br/>orientation · activity · shock / fall"]
        W["Optical wear detection<br/>on-body · contact quality"]
        O["Optical health sensing<br/>heart rate · SpO₂"]
        P["Power management<br/>fuel gauge · sleep"]
        B["Bluetooth LE<br/>frames · commands · health flags"]
        M -->|still enough to measure?| O
        W -->|worn and in contact?| O
        W -->|off body: pause sensors| P
        E --> B
        M --> B
        W --> B
        O --> B
    end
    B --> App["Local receiver<br/>PC · phone · gateway"]
    DSP["MATLAB health DSP<br/>PPG heart rate · fusion · BLE PHY"] -. "algorithms designed and verified" .-> O
    DSP -.-> M
```

Electrode contact, wear detection and motion are the gatekeepers of every health measurement:
data is streamed only when the sensor is on the body, in good contact and the signal is
trustworthy, and the receiver is always told why when it is not.

## Skills demonstrated

- **Biopotential acquisition:** 24-bit ECG analog front end, lead configurations, right-leg
  drive, DC lead-off detection, Wilson's central terminal, test signals and noise measurement
- **Wearable sensor integration:** IMU and optical proximity sensors over I²C, SPI front ends,
  interrupt-driven FIFO handling, run-time analog configuration, calibration
- **Bluetooth Low Energy:** custom GATT services, notifications and writes, 2M PHY, data length
  extension, MTU negotiation, binary framing with CRC, command and streaming protocols
- **Zephyr RTOS / nRF Connect SDK:** devicetree, custom bindings, shell and console, logging,
  asynchronous drivers, state machines, System OFF sleep
- **Reliability:** exact timing, explicit loss accounting, checksums, bus recovery and hot-plug
  detection, portable cores with host unit tests
- **Signal processing:** adaptive filtering (NLMS), spectral tracking, quaternion sensor fusion,
  GFSK modulation and detection, all verified against ground truth
- **Test tooling:** Python desktop applications and BLE receivers with live plots, 3D views,
  statistics, simulators and data recording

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

© Faizan Saleem Siddiqui. All rights reserved. The source code of the firmware projects is not published; the MATLAB projects are MIT-licensed.
