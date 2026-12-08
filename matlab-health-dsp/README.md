# Health DSP in MATLAB: Heart Rate, Orientation and the BLE Radio

![MATLAB](https://img.shields.io/badge/MATLAB-no%20toolboxes-0076A8?logo=mathworks&logoColor=white)
![Octave](https://img.shields.io/badge/GNU%20Octave-compatible-0790C0?logo=octave&logoColor=white)
![Tests](https://img.shields.io/badge/tests-51%20checks-2f855a)

The signal processing behind a health band, worked out in base MATLAB (no toolboxes, so every
algorithm is in the code) and tested against exact ground truth: the optical heart-rate
pipeline, the motion-sensor fusion that tells it when the wrist is still, and the Bluetooth LE
radio that carries the results. Full source code, test suites and figures are included.

| Project | What it does | Tests |
|---|---|---|
| [**Wrist PPG heart-rate estimator**](ppg-heart-rate-estimator) | Heart rate from a wrist optical (PPG) signal by beat-to-beat peaks and a tracked spectral peak; the running-arm motion artefact removed with an NLMS adaptive filter fed by the accelerometer: **47.5 bpm error without it, 0.1 bpm with it** | 12 |
| [**IMU orientation fusion and fall detection**](imu-orientation-fusion) | Quaternions; gyro integration, complementary, Mahony and Madgwick filters compared with exact ground truth (**Mahony 1.05° tilt RMS**); free fall → impact → stillness fall detector | 16 |
| [**Bluetooth LE 1M PHY simulator**](ble-gfsk-modem) | Packet with CRC-24 and whitening, GFSK modulation, channel filter and discriminator, access-address sync, carrier-offset removal: **0.1 % BER at 11.6 dB Eb/N0**, 0.7 dB from theory | 23 |

![Heart-rate tracks with and without motion-artefact removal](ppg-heart-rate-estimator/docs/hr_tracks.png)

*A simulated 3-minute run, heart rate climbing from 75 to 135 bpm. Without the accelerometer the
tracker locks onto the arm swing (47.5 bpm error); with NLMS cancellation it follows the heart rate
within 0.1 bpm.*

## How they relate to the firmware in this repository

| MATLAB model | Firmware counterpart |
|---|---|
| Orientation fusion, fall detection | [IMU motion sensing (BMI270)](../imu-motion-sensing-bmi270): the same Mahony filter runs in its desktop monitor |
| PPG heart rate + motion reference | optical sensing gated by [wear detection](../optical-wear-detection-rpr0720) and by the IMU's stillness |
| BLE 1M PHY | the radio under every BLE link here, including the [ECG / biopotential stream](../ecg-biopotential-ble-acquisition) |

## Running

```matlab
cd matlab-health-dsp/<project>
addpath tests;    run_tests        % prints every check, errors if one fails
addpath examples; make_figures     % redraws docs/*.png
```

These projects are also part of
[Automation-and-Signal-Processing-Projects](https://github.com/FaizanSSDQ/Automation-and-Signal-Processing-Projects/tree/main/matlab),
where continuous integration runs every test suite on MATLAB and GNU Octave.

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
