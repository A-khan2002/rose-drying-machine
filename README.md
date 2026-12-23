# Automatic Rose Drying Machine

Dries petals with gentle warm air. The Arduino runs warm-up, drying and cool-down, and ends the cycle when the chamber air becomes dry.

![Section drawing of the drying chamber with four trays, heater, fan and sensors](docs/chamber.png)

*Section drawing of the drying chamber.*

**[Project page](https://a-khan2002.github.io/rose-drying-machine/)** · Part of the [embedded projects collection](https://github.com/A-khan2002/projects)

> **Status:** The project notes report that the firmware compiles and its logic tests pass. It has **not yet been run on the finished hardware**, so check each output step by step.

## Contents

- [Overview](#overview)
- [Features](#features)
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [Software and architecture](#software-and-architecture)
- [Installation, setup and running](#installation-setup-and-running)
- [Drawings and images](#drawings-and-images)
- [Tests](#tests)
- [Applications](#applications)
- [Limitations](#limitations)
- [Future improvements and variants](#future-improvements-and-variants)
- [Safety](#safety)
- [License](#license)

## Overview

Rose petals keep their colour best with gentle heat. This dryer circulates warm air through four mesh trays, follows a three-stage programme and stops when the chamber air is dry. Two independent temperature sensors guard the heater.

## Features

- Three-stage programme that finishes by humidity, with a maximum time
- Heater never runs without the fan, and pauses when the door opens
- Two independent sensors; any failure switches the heater off and latches
- CSV log for drying curves

## How it works

1. **Warm-up:** the chamber is held at 36 °C for 45 minutes.
2. **Drying:** the chamber is held at 42 °C for at least 90 minutes, until humidity is 22% or lower. The limit is 8 hours.
3. **Cool-down:** the fan runs for 15 minutes without heat.
4. If the door opens, heater and fan stop and the timer waits.
5. Above 70 °C at the heater outlet or 55 °C in the chamber, or when a sensor fails, the heater switches off and the fault stays active.
6. Every reading is sent as CSV over USB for drying curves.

## Hardware

| Part | Qty |
|---|---|
| Arduino Nano | 1 |
| DHT22 | 1 |
| 10k NTC (B 3950) and 10k resistor | 1 |
| 12 V PTC heater 50-100 W | 1 |
| 12 V fan 80-120 mm | 1 |
| DC solid-state relay or relay module (active HIGH) | 1 |
| KSD301 85 °C normally-closed thermal switch | 1 |
| IRLZ44N MOSFET, 220 ohm, 10k, 1N4007 | 1 |
| 16x2 LCD with I2C backpack | 1 |
| Push button, door micro-switch, buzzer | 1 |
| 12 V 10 A supply, LM2596, fuse | 1 |
| Box 40 x 30 x 50 cm, foil, 4 mesh trays | 1 |

### Signal connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| Outlet NTC 10k | middle | A0 | `PIN_NTC` |
| Buzzer | + | D7 | `PIN_BUZZ` |
| Fan MOSFET | Gate (220 ohm) | D6 | `PIN_FAN` |
| Heater SSR / relay | IN + | D5 | `PIN_HEATER` |
| Start / stop button | 1 | D4 | `PIN_BUTTON` |
| Door switch | 1 | D3 | `PIN_DOOR` |
| DHT22 | DATA | D2 | `PIN_DHT` |

All connections, including power and ground: [pinout.csv](hardware/pinout.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/rose-drying-machine-architecture.svg)

The firmware is Arduino C++ for the Arduino Nano. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `rose_dryer.ino` | Sensors, button, LCD and CSV output |
| `config.h` | Pins and temperature limits |
| `dryer_logic.h` | Drying programme, settings and safety rules |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Tools > Manage Libraries** install: `DHT sensor library`, `Adafruit Unified Sensor`, `LiquidCrystal I2C`.
3. Select **Arduino Nano**. If the upload fails, choose **ATmega328P (Old Bootloader)**.
4. Upload `firmware/rose_dryer` with the heater **disconnected** and check fan, door switch and display.
5. Unplug the DHT22: the display must show a fault within about 15 s.
6. Connect the heater and stay with the machine for the whole first run.
7. Change temperatures and times in `dryer_logic.h` (`DryerSettings`).

## Drawings and images

### Wiring diagram

![Wiring diagram of sensors, heater relay, fan MOSFET and LCD](docs/wiring.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Drying rose petals for crafts and potpourri
- Small tests of drying curves
- Teaching state machines and layered safety

## Limitations

- The end point is estimated from air humidity, not from the weight of the petals.
- The times and temperatures are starting values and need a trial with your own petals.
- The dryer must never run unattended.

## Future improvements and variants

- **Solar dryer:** Replace the heater with a black solar air collector
- **Weight based:** HX711 load cell under the trays gives the real water loss
- **Food dryer:** Different settings for mint, chilli or fruit

## Safety

- Heater plus dry petals is a fire risk. The KSD301 cut-out is not optional. Never leave it running unattended.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.
