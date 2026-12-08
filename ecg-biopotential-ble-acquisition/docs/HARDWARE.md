# Hardware

- [1. Parts](#1-parts)
- [2. Wiring: nRF52840 DK to the AFE board](#2-wiring-nrf52840-dk-to-the-afe-board)
- [3. Logic levels](#3-logic-levels)
- [4. Electrodes](#4-electrodes)
- [5. Bring-up checks](#5-bring-up-checks)
- [6. Safety](#6-safety)

## 1. Parts

| Part | Role |
|---|---|
| Nordic nRF52840 DK (PCA10056) | MCU + Bluetooth LE; the target for a wearable board with the same nRF52840 |
| TI AFE1594EVM, AFE board DC318 | two AFE159RP4 (4-channel, 24-bit biopotential front ends), DB15 electrode connector, 4.096 MHz clock |
| TI AFE1594EVM, MCU board DC241 | used only as the AFE board's power supply (AVDD 5 V, VDD 1.8 V, IOVDD 1.8 V); its digital connector is not plugged in |
| TXS0108E level shifter | only when the DK runs at 3.0 V (see section 3) |
| MAX17055 + single Li-ion cell | optional fuel gauge on I²C |
| ECG cable (DB15) + Ag/AgCl electrodes | or a patient simulator for repeatable tests |

## 2. Wiring: nRF52840 DK to the AFE board

![AFE board pinout](img/afe_board_pinout.png)

| DK pin | Direction | DC318 | Signal |
|---|---|---|---|
| P1.05 | → | J2-3 | SCLK (both AFEs) |
| P1.07 | → | J2-1 | SDIN / MOSI |
| P1.06 | ← | J2-2 | SDOUT / MISO |
| P1.08 | → | J2-4 | CSZ (one select; chip addresses 00 / 01) |
| P1.04 | → | J4-3 | RESETZ (both AFEs, active low) |
| P1.03 | ← | J2-5 | AFE1 GPIO1 = MAIN_FIFO_FULL (data-ready) |
| P1.02 | → | J3-3 | AFE1 PDN |
| P1.01 | → | J3-4 | AFE2 PDN |
| GND | — | J4-1 | AFE_IOVSS |
| P0.26 / P0.27 | ↔ | — | MAX17055 SDA / SCL (optional) |

The same pins are in [boards/nrf52840dk_nrf52840.overlay](../boards/nrf52840dk_nrf52840.overlay).

## 3. Logic levels

The AFE board's digital side (IOVDD) is 1.8 V on this kit. AFE inputs tolerate IOVDD + 0.3 V only.

| Setup | How |
|---|---|
| DK at 1.8 V | DK switch SW9 to USB, VDD set to 1.8 V; wire straight |
| DK at 3.0 V | TXS0108E: B side = DK VDD, A side = AFE IOVDD (DC318 J3-1), OE = VCCA |
| Wearable board | nRF52840 and AFE IOVDD on one 1.8 V rail; no shifter (AFE IOVDD range 1.65–3.6 V) |

## 4. Electrodes

DB15 electrode inputs E1–E6 go to AFE1 (E7–E12 to AFE2). Montage 1 (limb-lead ECG):

| Electrode | AFE input | Placement |
|---|---|---|
| RA | E1 | right arm / below right clavicle |
| LA | E2 | left arm / below left clavicle |
| LL | E3 | left leg / lower left abdomen |
| RL | E5 | right leg / lower right abdomen: **driven** by the RLD amplifier (bias) |

Lead I = LA − RA (CH1), lead II = LL − RA (CH2), lead III = LL − LA (CH3). Montage 2 uses E1 and E2
as a two-electrode chest patch with E5 as bias; montage 3 uses E1–E2 and E3–E4 as two bipolar pairs.

## 5. Bring-up checks

1. Supplies on the AFE board: AVDD 5 V, VDD 1.8 V, IOVDD 1.8 V.
2. Boot log: `AFE1 found (DESIGN_ID 0x02)`.
3. `?` over BLE or the console: every register reads back the programmed value.
4. `]` (10 Hz square, large): a clean square wave on both streamed channels; `d` to return.
5. `0` (inputs shorted): noise about 4 µVpp at gain ×9 (datasheet), then `d`.
6. Electrodes on: contact `0x11`, full frames; remove LA: contact `0x00`, status frames, lead-off bit E2.

The lead-off current-source register (0x102) is programmed with one bit per electrode; confirm
the bit order with step 6 on a new board revision.

## 6. Safety

This is a development platform, **not a medical device**. Power the electrode side from a
battery or an isolated supply only, never from mains-powered equipment connected to a person.
