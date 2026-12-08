# Firmware architecture

- [1. Layers](#1-layers)
- [2. Threads and contexts](#2-threads-and-contexts)
- [3. Data path](#3-data-path)
- [4. Stream gate](#4-stream-gate)
- [5. AFE programming](#5-afe-programming)
- [6. Timing and throughput](#6-timing-and-throughput)
- [7. Resources](#7-resources)
- [8. Design decisions](#8-design-decisions)

## 1. Layers

```mermaid
flowchart TB
    subgraph CORE["core/ · portable C11, host-tested"]
        P["bp_packet<br/>16 / 514-byte frames, CRC-8"]
        C["bp_cmd<br/>ASCII command parser"]
        A["bp_afe<br/>FIFO decoder, montages,<br/>register sequence"]
        S["bp_stream<br/>gate, 50-sample blocks,<br/>data-ready health"]
    end
    subgraph SRC["src/ · Zephyr / nRF Connect SDK"]
        D["afe1594<br/>SPI driver, FIFO drain"]
        B["ble_link<br/>GATT, PHY, MTU, RSSI"]
        G["gauge<br/>MAX17055"]
        APP["app<br/>one thread: commands,<br/>acquisition, scheduling"]
    end
    APP --> D & B & G
    APP --> P & C & A & S
```

Everything in `core/` has no Zephyr dependency and is compiled unchanged by the firmware and by
`tests/test_core.c` (233 checks, including a simulated AFE feeding the whole data path).

## 2. Threads and contexts

| Context | Work |
|---|---|
| GPIO interrupt (AFE GPIO1, FIFO watermark) | gives a semaphore, nothing else |
| BT RX (GATT write) | copies the write into a message queue (8 × 64 B), gives the semaphore |
| **app thread** (priority 5) | runs commands, drains the FIFO, decodes, packs, notifies, sends status frames, reads battery / temperature / RSSI once a second |
| main thread | UART console: reads lines, posts them to the same queue |
| BT host / controller | Nordic SoftDevice Controller |

The app thread is the only owner of the AFE, the montage and the stream state, so none of them
needs a lock, and a command can never change the AFE between two FIFO reads.

## 3. Data path

```mermaid
sequenceDiagram
    participant AFE as AFE159RP4
    participant ISR as GPIO ISR
    participant APP as app thread
    participant BLE as BLE link
    participant RX as receiver
    AFE->>ISR: GPIO1 high: FIFO holds 70 words (10 frames, 40 ms at 250 SPS)
    ISR->>APP: k_sem_give
    APP->>AFE: read POINTER_DIFF (0x210)
    APP->>AFE: one burst read of 0x3FF: Read Start word + n words
    loop every 24-bit word
        APP->>APP: bp_fifo_word: TAG? collect 7, XOR = 0? timestamp gap?
        APP->>APP: bp_stream_frame: lead status, contact, pack A/B
    end
    APP->>BLE: 514-byte notification after every 50 samples
    BLE->>RX: notify (2M PHY, 2 to 3 LL packets)
    Note over APP,RX: no full frame for one period -> 16-byte status frame
```

## 4. Stream gate

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Settling: b (program AFE, GEN_SYNC)
    Settling --> Streaming: data-ready healthy (500 ms window)\nand electrodes on
    Streaming --> Gated: lead-off on a watched electrode\nor < 80 % of frames
    Gated --> Streaming: contact back and frames healthy
    Streaming --> Idle: s / a0 / sp
    Gated --> Idle: s
    note right of Gated
        partial block dropped, counter keeps counting,
        16-byte status frame every 50 / rate s
    end note
```

## 5. AFE programming

`bp_montage_regs()` turns a montage into the register sequence; `app.c` writes it after a RESETZ
pulse and ends with a GEN_SYNC pulse. Order follows the datasheet power-up table:

| Step | Register | Value (montage 1) | Purpose |
|---|---|---|---|
| clock | 0x009 | 0x000002 | external 4.096 MHz |
| sync | 0x008 | 0x000000 | single AFE, internal sync |
| bandgap | 0x040 | 0x000002 | PROG_BG_RES, after a 10 ms wait |
| ADC | 0x002 | 0x000001 | 2× mode |
| enables | 0x004 | 0x000A50 | CM_IN, RLD amplifier, lead-off current + comparators |
| RLD / CM | 0x047, 0x048 | 0x000400, 0x000007 | 50 kΩ RLD input, CM from E1–E3 |
| channels | 0x0C3–0x0C6 | 0x000621, 0x000631, 0x000632, 0x000600 | leads I, II, III, gain ×4; CH4 off |
| channel enable | 0x005 | 0x000007 | CH1–CH3 |
| digital | 0x0CB | 0x000252 | 250 SPS, LPF code 2 |
| lead-off | 0x102, 0x104 | 0x000007, 0x000008 | current sources on E1–E3, 16 nA |
| bias | 0x106 | 0x000300 | E5 driven by the RLD amplifier |
| FIFO | 0x184 | 0x080003 | TAG, TIMESTAMP, ECG1–4, CHECKSUM |
| interrupt | 0x1C1–0x1C3 | 2, 2, 1 | GPIO1 = MAIN_FIFO_FULL |
| FIFO on | 0x182 | 0x000460 → 0x000461 | watermark 70 words, enable |

AFE2 on the same board is not used: its bandgap is set and it is held in hardware power-down.

## 6. Timing and throughput

| Item | 250 SPS | 1 kSPS |
|---|---|---|
| FIFO interrupt | every 40 ms | every 10 ms |
| SPI burst (70 words + 2 + 3 bytes at 8 MHz) | 0.22 ms | 0.22 ms |
| Full frames | 5 / s | 20 / s |
| BLE payload | 2570 B/s | 10.3 kB/s |
| Status-only (electrodes off) | 80 B/s | 320 B/s |
| AFE FIFO depth | 1024 words = 146 frames = 585 ms of slack | 146 ms |

At 2M PHY and 251-byte data length a 514-byte notification is three link-layer packets; with a
15 ms connection interval the link carries several times the 1 kSPS rate.

## 7. Resources

nRF52840 DK build (NCS v3.1.1): **FLASH 177.9 KB (17 %)**, **RAM 69.7 KB (27 %)**, most of it
the BLE controller and host buffers sized for MTU 517.

## 8. Design decisions

| Decision | Why |
|---|---|
| Same frame layout for data and status (16-byte prefix) | the receiver parses one structure; electrode and battery state arrive with every frame |
| Status-only frames while electrodes are off | 32× less airtime, the link stays up, the user sees contact state immediately |
| Dispatch on length | one characteristic for data and text, no protocol byte to fail |
| CRC-8 on full frames | cheap on both sides; BLE has its own CRC, this one also covers the firmware's buffers |
| Counter counts every acquired sample | gaps are measurable in time, not only in frames |
| Watermark interrupt + burst read | one SPI transaction per 40 ms instead of one per sample; FIFO gives 585 ms of slack against BLE stalls |
| Decoder checks XOR checksum and timestamp | a corrupted SPI word or a lost frame is counted and resynchronised, never plotted |
| Single owner thread | no locks around the AFE or the stream state; commands are serialised with the data path |
| Portable core + host tests | protocol, parser and decoder verified on a PC, including an end-to-end simulated ECG |
