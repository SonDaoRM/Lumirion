# Wiring & pinouts

![Power and data diagram](images/system-diagram.svg)

The TeensyFOC tables below are taken from the board's netlist
([../electronics/teensy-foc/production/netlist.ipc](../electronics/teensy-foc/production/netlist.ipc)).
Wire colours and connector choices for the off-board runs are shown in the build video.

## Power distribution

```
Li-ion pack ──► main switch ──► 2.5 A fuse ──┬──► 12 V : Pandar 40P
  (12 V)                                     ├──► 12 V : SimpleFOC Mini (motor supply)
                                             └──► DC-DC converter ──► 5 V : Raspberry Pi 5
```

| Rail | Feeds | Notes |
| --- | --- | --- |
| 12 V (battery) | Switch → fuse → everything | Fuse on the **positive** leg, close to the pack |
| 12 V | Pandar 40P | Check the lidar's input range in Hesai's manual before connecting |
| 12 V | SimpleFOC Mini | Motor supply |
| 5 V | Pi 5 + NVMe HAT + cooler | From the converter's USB output. Measure it before plugging in the Pi |
| 5 V | Teensy 4.0 | Over its USB cable from the Pi, or into `J8` (VIN) on the carrier — not both |

Spade connectors on the battery, switch and fuse runs.

## TeensyFOC connectors

| Ref | Type | Pin 1 → n | Goes to |
| --- | --- | --- | --- |
| J4 | JST-XH 5 | GND, IN1, IN2, IN3, EN | SimpleFOC Mini control header |
| J5 | JST-XH 4 | 3.3 V, GND, SCL, SDA | Motor encoder (I2C; the firmware expects an AS5600) |
| J6 | JST-XH 3 | TX1, RX1, GND | Serial1, optional UART link to the Pi |
| J8 | JST-XH 2 | VIN, GND | 5 V input to the Teensy |

## Teensy 4.0 pin use

| Signal | Teensy pin | Connector |
| --- | --- | --- |
| IN1 | 4 | J4-2 |
| IN2 | 3 | J4-3 |
| IN3 | 2 | J4-4 |
| EN | 5 | J4-5 |
| SDA | 18 | J5-4 |
| SCL | 19 | J5-3 |
| RX1 | 0 | J6-2 |
| TX1 | 1 | J6-1 |

Unused pins are broken out on plain 2.54 mm sockets: `J7` (pins 12, 11, 10, 9, 8, 7, 6),
`J9` (23, 22, 21, 20), `J10` (17, 16, 15, 14, 13) and `J11` (On/Off, Program, 3.3 V, VBAT).

## Teensy ↔ Raspberry Pi

The Pi reads the Teensy over **USB serial**, so a USB cable from the Teensy to the Pi is all that
is needed. The firmware mirrors the same encoder frames on Serial1 (`J6`, 230400 baud) if you would
rather use the Pi's GPIO UART; the encoder bridge takes the port as a parameter.

## Motor

Three phase wires from the SimpleFOC Mini's motor terminals to the 4015 motor. Phase order sets
direction — if the head turns the wrong way, swap any two.

## Lidar

The Pandar 40P connects to the Pi's Ethernet port. Crimp the RJ45 to standard T568B. The Pi's
Ethernet port sits on its own static subnet for the lidar; addressing is handled in the software
docs — [hardware setup](../../docs/HARDWARE_SETUP.md).

The lidar's own connector pinout (power and Ethernet pairs) is in Hesai's Pandar 40P user manual.
