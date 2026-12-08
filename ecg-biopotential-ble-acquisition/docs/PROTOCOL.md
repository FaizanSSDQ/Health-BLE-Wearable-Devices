# BLE protocol

- [1. Service](#1-service)
- [2. Receiving: dispatch on length](#2-receiving-dispatch-on-length)
- [3. Status-only frame (16 bytes)](#3-status-only-frame-16-bytes)
- [4. Full frame (514 bytes)](#4-full-frame-514-bytes)
- [5. Commands](#5-commands)
- [6. Replies](#6-replies)
- [7. Receiver checklist](#7-receiver-checklist)

![Frame layout](img/packet.png)

## 1. Service

| Item | UUID | Properties |
|---|---|---|
| Service | `6b1d0001-52a4-4c1e-8f3a-2d9e7c5b4a10` | primary, advertised |
| TX | `6b1d0002-52a4-4c1e-8f3a-2d9e7c5b4a10` | notify: binary frames and ASCII replies |
| RX | `6b1d0003-52a4-4c1e-8f3a-2d9e7c5b4a10` | write, write without response: ASCII commands |

Advertising name `BIOPOT-NODE`. After connecting, the node requests the 2M PHY, a 251-byte
data length, a 7.5–15 ms connection interval and an ATT MTU exchange. A 514-byte notification
needs **ATT MTU 517**. With a smaller MTU the node sends status-only frames and one text warning.

## 2. Receiving: dispatch on length

| Notification length | Meaning |
|---:|---|
| 16 | status-only frame |
| 514 | full frame |
| anything else | ASCII text (replies, register dump, battery lines) |

The node never sends text of length 16 or 514 (it splits such a reply into two notifications),
so the length alone is a safe first test. Do not search for `0xA0` to find a frame start: it is
the start marker of each sample, inside the full frame.

## 3. Status-only frame (16 bytes)

| Byte | Field | Encoding |
|---:|---|---|
| 0 | start marker | `0x1F` |
| 1 | electrode contact | `0x11` every watched electrode on the skin, `0x00` lead off |
| 2 | battery state of charge | % (0 when no fuel gauge) |
| 3–4 | battery current | int16 LE, mA, + = charging |
| 5–6 | nRF52840 die temperature | int16 LE, °C × 4 |
| 7–8 | lead status | uint16 LE, see below |
| 9 | RSSI | int8, dBm |
| 10 | firmware major | |
| 11 | firmware minor, patch | high nibble minor, low nibble patch (`0x00` = x.0.0) |
| 12 | AFE present | `0x11` / `0x00` (DESIGN_ID answered 0x02) |
| 13 | fuel gauge present | `0x11` / `0x00` |
| 14 | data-ready health | `0x11` ≥ 80 % of the expected AFE frames arrived in the last 500 ms; `0x00` stopped or fault |
| 15 | end marker | `0x1F` |

Lead status (bytes 7–8):

| Bit | Meaning |
|---|---|
| 0–5 | DC lead-off on electrode E1 … E6 (AFE TAG_WORD D7–D12) |
| 6 | RLD (bias amplifier) status |
| 7 | common-mode status |
| 8–11 | AC lead status, channel 1 … 4 |
| 12 | ECG saturation on any channel |
| 13 | AFE FIFO checksum error in the last second |

"Contact" looks only at the electrodes the streamed channels use and that carry a lead-off
current, excluding the driven bias electrode. With lead-off detection off (`lead0`) or a test
source selected, contact is always `0x11`.

## 4. Full frame (514 bytes)

| Bytes | Content |
|---|---|
| 0–15 | the status prefix (same layout as section 3) |
| 16–465 | 50 samples × 9 bytes |
| 466–512 | reserved, zero |
| 513 | CRC-8 over bytes 0–512: polynomial 0x07, init 0x00, no reflection, no final XOR (CRC-8/SMBUS, check value 0xF4) |

Sample (9 bytes):

| Byte | Content |
|---:|---|
| 0 | `0xA0` |
| 1 | sample counter, mod 256 |
| 2–4 | stream channel A, 24-bit two's complement, MSB first |
| 5–7 | stream channel B, same |
| 8 | `0xC0` |

- The counter counts every sample the AFE produced while acquiring, also those not sent
  during lead-off. Consecutive inside a frame; a jump between frames = samples not sent.
- Voltage at the electrodes: **µV = code × 0.673 / gain** (AVDD 5 V, 2× ADC mode;
  0.3365 at AVDD 3.3 V). Gain is the PROG_GAIN_INA value of the channel, see section 5.
- Rate: frames per second = sample rate / 50 (5 at 250 SPS, 20 at 1 kSPS).

## 5. Commands

Written to RX exactly as shown, no line ending. Case-sensitive. One write may carry one
multi-character token, or a run of single-character commands (`"1234"` switches off four channels).
The UART console accepts the same commands, one per line.

### Streaming and session

| Command | Action |
|---|---|
| `b` | program the AFE with the current montage, start acquisition and BLE frames |
| `s` | stop acquisition (status frames continue) |
| `sp` | deep sleep (System OFF) now, BLE only; button 1 wakes the node. The receiver owns the idle timeout |
| `v`, `i` | reset and re-probe the AFE (restarts acquisition if it was running) |
| `?` | register dump: `REGS:BEGIN`, one `0xRRR=0xVVVVVV` line per programmed register, `REGS:END` |
| `V` | firmware version |
| `d` | restore the defaults of the current montage |
| `D` | describe those defaults |
| `BN` | stop BLE frames, keep acquiring (`b` resumes) |
| `rt` | reset the MCU |

### Montages

| Command | Montage | Rate | Stream A / B |
|---|---|---|---|
| `c1` | 3-electrode limb-lead ECG: RA = E1, LA = E2, LL = E3, RL = E5 driven; CH1 lead I, CH2 lead II, CH3 lead III; gain ×4 | 250 SPS | lead I / lead II |
| `c2` | single-lead chest patch: E1 (+), E2 (−), E5 bias; CH2 inputs shorted as a noise reference; gain ×6.5 | 250 SPS | patch lead / noise reference |
| `c3` | two bipolar channels (surface EMG and similar): E1–E2, E3–E4; gain ×2 | 1000 SPS | CH1 / CH2 |

### Channels

| Command | Action |
|---|---|
| `1` … `4` | channel off |
| `!` `@` `#` `$` | channel 1 … 4 on |
| `5`…`8`, `%^&*` | rejected: the AFE has 4 channels |
| `x<ch><power><gain><P><N><cm><slot>X` | full channel configuration (below) |

`x` fields, one character each (whitespace ignored, 10 s to complete, may span writes):

| Field | Values |
|---|---|
| ch | `1`–`4` |
| power | `0` on, `1` off |
| gain | PROG_GAIN_INA code: `0` ×2, `1` ×3, `2` ×1.25, `3` ×1.6, `4` ×6.5, `5` ×9, `6` ×4, `7` ×5 |
| P, N | input mux, hex: `0` RLD_REF, `1`–`6` electrode E1–E6, `C` WCT (P only), `D` test pattern, `E` RLD_IN |
| cm | `1` add the channel's electrodes to common-mode sensing |
| slot | `0` not streamed, `1` stream channel A, `2` stream channel B (moves the slot from another channel) |

Examples:

| Command | Meaning |
|---|---|
| `x1062111X` | CH1 on, ×4, P = E2, N = E1 (lead I), electrodes in CM, stream A |
| `x406C402X` | CH4 on, ×4, P = WCT, N = E4 (chest electrode), stream B |

WCT (Wilson's central terminal) exists only on the **positive** input mux, so a chest lead is
measured as WCT − V and the receiver inverts the sign. `x4064C02X` (WCT on N) is rejected.

### Test sources (all powered channels)

| Command | Source |
|---|---|
| `0` | inputs shorted to RLD_REF (noise floor) |
| `-` / `=` | 1 Hz / 10 Hz square, small amplitude |
| `[` / `]` | 1 Hz / 10 Hz square, large amplitude |
| `p` | DC level |

`d` (or `cN`) leaves test mode.

### Lead-off detection

| Command | Action |
|---|---|
| `lead` | DC lead-off on (16 nA current sources + comparators) |
| `lead0` | off |
| `z<ch><p><n>Z` | current source on the P / N electrode of channel ch (`0`/`1`), e.g. `z101Z` |

### Power and battery

| Command | Action |
|---|---|
| `a0` / `a1` | AFE hardware power-down / power-up (service use) |
| `q` | `Battery: 87%` |
| `E` | full battery line: %, mV, mA, °C, cycles, charging state |
| `R` / `U` / `I` | temperature / voltage / current |
| `Q` / `W` | 2 s CSV battery stream on / off (`BATT,t,soc,mV,mA,degC`) |
| `~` / `` ` `` | 1 s `Battery: N%` stream on / off |
| `rr`, `M` | fuel-gauge model reset and relearn |

## 6. Replies

| Form | Meaning |
|---|---|
| `Success: …$$$` | command done (the `$$$` ends the reply) |
| `ERR: …` | rejected or failed |
| `REGS:BEGIN` … `REGS:END` | register dump |
| `Battery:`, `Temperature:`, `Voltage:`, `Current:`, `BATT,` | battery replies |

Example: `c2` → `Success: montage selected; montage 2: single-lead patch ECG + noise reference, 250 SPS, bias E5, lead-off on; CH1 E1-E2 x6.5 [A]; CH2 REF-REF x6.5 [B]; CH3 off; CH4 off$$$`

## 7. Receiver checklist

1. Request MTU 517, then enable notifications on TX.
2. Dispatch on length (16 / 514 / text) before parsing anything.
3. Full frame: check the CRC, then the `0xA0` / `0xC0` markers of all 50 samples.
4. Show contact, battery, RSSI and health from every frame; plot only full frames.
5. Use the counter to detect gaps; the status frames tell why (contact, data-ready).
6. One command in flight at a time; wait for `Success:` or `ERR:`.

`tools/biopot_receiver.py` does all of this and writes the samples to CSV in microvolts.
