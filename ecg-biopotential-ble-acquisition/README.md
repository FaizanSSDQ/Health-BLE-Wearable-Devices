# Wearable Biopotential (ECG) Data Acquisition and BLE Transmission

**Firmware for a wearable biopotential recorder: a TI AFE1594 24-bit analog front end acquires
ECG (and other biopotential signals such as EMG) from body electrodes, an nRF52840 running
Zephyr RTOS checks and packs the samples, and Bluetooth LE streams them to a local receiver
together with electrode contact, battery and link health.**

![MCU](https://img.shields.io/badge/MCU-nRF52840-00A9CE?logo=nordicsemiconductor&logoColor=white)
![RTOS](https://img.shields.io/badge/RTOS-Zephyr%20%2F%20nRF%20Connect%20SDK%203.1-7929D2)
![AFE](https://img.shields.io/badge/AFE-TI%20AFE1594%20%C2%B7%2024--bit%20%C2%B7%204%20ch-CC0000)
![BLE](https://img.shields.io/badge/Bluetooth%20LE-2M%20PHY%20%C2%B7%20MTU%20517-0082FC?logo=bluetooth&logoColor=white)
![Tests](https://img.shields.io/badge/host%20tests-233%20checks%20passing-2f855a)

> 🔒 **Code hidden by the author.** Every source file is published as a stub showing about 10 %
> of its lines. Request full access at **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.

---

![System overview](docs/img/system.png)

## What it does

- **Acquires** up to four biopotential channels from the TI AFE159RP4 (AFE1594 kit) over SPI:
  24-bit, gain ×1.25 to ×9, 125 SPS to 8 kSPS, 4 µVpp input noise, right-leg drive (bias),
  DC lead-off detection on every electrode, Wilson's central terminal for chest leads.
- **Reads the AFE FIFO in bursts** on its watermark interrupt (one SPI transaction per 10
  samples), and **checks every frame**: XOR checksum, frame-start tag, 22-bit timestamp for lost
  frames, lead-off and saturation flags.
- **Streams over Bluetooth LE** in two frame types on one notify characteristic:
  - a **514-byte full frame**: a 16-byte status prefix, then 50 samples of two channels, then a CRC-8;
  - a **16-byte status-only frame**, sent instead while the electrodes are off the skin, so the
    receiver always sees contact, battery and health at 32× less airtime.
- **Takes ASCII commands** on a write characteristic (and on the UART console):
  - start and stop;
  - montages: limb-lead ECG, chest patch, bipolar EMG;
  - per-channel configuration: gain, input mux, stream slot;
  - lead-off sources;
  - internal test signals;
  - register dump;
  - battery queries;
  - deep sleep.
- **Local receiver** (`tools/biopot_receiver.py`, Python + bleak):
  - classifies each notification by its length;
  - checks the CRC and the sample markers;
  - finds sample gaps;
  - converts samples to microvolts and logs them to CSV;
  - sends the commands typed on the keyboard.

## Highlights

| | |
|---|---|
| **Signal chain** | 3-electrode limb-lead ECG (leads I, II, III) with a driven right leg; single-lead chest patch with a shorted noise-reference channel; two bipolar EMG channels at 1 kSPS |
| **Integrity** | AFE checksum + timestamp on every frame, CRC-8 on every BLE frame, start/stop markers on every sample, a counter that shows exactly how many samples were not sent |
| **Smart gating** | full frames only while the electrodes are on the skin, the AFE answers and data-ready frames arrive at ≥ 80 % of the expected rate; status frames otherwise |
| **Throughput** | 250 SPS → 5 frames/s (2.6 kB/s); 1 kSPS → 20 frames/s; 2M PHY, 251-byte data length, ATT MTU 517 |
| **Robust firmware** | one owner thread for AFE, montage and stream (no locks on the data path), 585 ms of AFE FIFO slack against radio stalls, FIFO resync after corrupted words |
| **Verified** | 233 host checks on the portable core, including a simulated ECG passed through the decoder, the gate and the BLE frames end to end; C frames cross-checked against the Python receiver |
| **Small** | 177.9 KB flash (17 %), 69.7 KB RAM (27 %) on the nRF52840 |

## Hardware

![AFE board pinout used for the nRF52840 wiring](docs/img/afe_board_pinout.png)

*The AFE board (DC318) of the TI AFE1594 kit, drawn from its PCB files: SPI, RESETZ, power-down
and interrupt pins that the nRF52840 drives. Full wiring, logic levels and electrode placement:
[docs/HARDWARE.md](docs/HARDWARE.md).*

### Front-end captures on the real board

The nRF52840 drives the AFE board directly over SPI; these captures were taken on that hardware
during front-end bring-up:

![Internal 10 Hz square test signal](docs/img/capture_test_square_10hz.png)

*AFE internal test pattern, 10 Hz square, gain ×2, 500 SPS: 421.6 mVpp at the AFE input, exact
50.000 % duty cycle, no lost samples in 11 s.*

![Inputs shorted: noise floor](docs/img/capture_shorted_input_noise.png)

*Inputs shorted, gain ×9, 500 SPS: about 4 µVpp of noise, the datasheet value. This is the floor
under every ECG and EMG measurement.*

## BLE frames

![BLE frame layout](docs/img/packet.png)

The receiver decides by length: **16 bytes = status only, 514 bytes = full frame**, anything else
is a text reply. Byte-by-byte tables, all commands and the receiver checklist:
[docs/PROTOCOL.md](docs/PROTOCOL.md).

| Command | Action |
|---|---|
| `b` / `s` | start / stop acquisition |
| `c1` `c2` `c3` | montage: limb-lead ECG · chest patch + noise ref · bipolar EMG 1 kSPS |
| `x1062111X` | channel 1: on, gain ×4, P = E2, N = E1, common mode, stream slot A |
| `z101Z` | lead-off current on the N electrode of channel 1 |
| `lead` / `lead0` | DC lead-off detection on / off |
| `0` `-` `=` `[` `]` `p` | test sources: shorted, square 1 / 10 Hz (small, large), DC |
| `?` | register dump (`REGS:BEGIN` … `REGS:END`) |
| `q` `E` `R` `U` `I` | battery: %, details, temperature, voltage, current |
| `sp` | deep sleep (receiver decides the idle timeout) |

## Firmware architecture

```mermaid
flowchart LR
    AFE["AFE159RP4<br/>FIFO 1024 words"] -- "GPIO1 watermark" --> ISR["GPIO ISR<br/>give semaphore"]
    ISR --> T["app thread"]
    RX["BLE RX write /<br/>UART line"] -- "message queue" --> T
    T -- "SPI burst read" --> AFE
    T --> DEC["FIFO decoder<br/>tag · checksum · timestamp"]
    DEC --> GATE{"contact,<br/>AFE, data-ready?"}
    GATE -- yes --> PACK["50-sample block<br/>→ 514 B + CRC-8"]
    GATE -- no --> STAT["16 B status frame<br/>every 50 / rate s"]
    PACK --> TX["BLE notify"]
    STAT --> TX
    TX --> R["local receiver"]
```

Threads, timing, the AFE register sequence and the design decisions:
[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Source code

> 🔒 **Code hidden by the author.** Every source file in this folder is published as a stub:
> about 10 % of its lines (the start and the end), with the rest hidden. The documentation,
> diagrams and captures are complete. Request full access at
> **[faizansaleemsdq@yahoo.com](mailto:faizansaleemsdq@yahoo.com)**.


## Technology

**Firmware:** Embedded C · Zephyr RTOS / nRF Connect SDK 3.1 · nRF52840 · SPI with EasyDMA ·
GPIO interrupts · Bluetooth LE GATT (notify / write, 2M PHY, data length extension, MTU 517,
RSSI via HCI) · I²C fuel gauge · System OFF sleep
**Signal:** TI AFE159RP4 biopotential AFE · ECG lead configurations · right-leg drive ·
DC lead-off detection · Wilson's central terminal · internal test pattern
**Tools:** Python receiver (bleak, asyncio) · host unit tests in C · CRC-8 · CSV logging

## Repository layout

```
ecg-biopotential-ble-acquisition/
├── core/        portable C: bp_packet (frames, CRC-8), bp_cmd (command parser),
│                bp_afe (FIFO decoder, montages, registers), bp_stream (gate, scheduling)
├── src/         Zephyr: main, app (owner thread), afe1594 (SPI driver),
│                ble_link (GATT, PHY, MTU, RSSI), gauge (MAX17055)
├── boards/      nrf52840dk_nrf52840.overlay (AFE wiring)
├── tests/       test_core.c (233 checks, simulated ECG end to end)
├── tools/       biopot_receiver.py (local BLE receiver, CSV)
├── docs/        ARCHITECTURE.md · PROTOCOL.md · HARDWARE.md · img/
├── CMakeLists.txt  Kconfig  prj.conf  Makefile
```

## Status

The AFE front end runs on hardware with the nRF52840 (captures above). The BLE firmware v1.0.0
builds for the nRF52840 DK and passes all host tests, including the end-to-end simulation; the
next step is recording on the body with the 3-electrode montage.

> This is a development platform, **not a medical device**. Power the electrode side from a
> battery or an isolated supply only.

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
