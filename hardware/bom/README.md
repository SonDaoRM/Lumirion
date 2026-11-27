# Bill of Materials

Everything needed to build one Lumirion scanner. Quantities are per unit.
Machine-readable version: [lumirion-bom.csv](lumirion-bom.csv).

> **Affiliate disclosure:** Amazon links below are affiliate links. If you buy through them I earn a
> small commission at no extra cost to you. Nothing here was chosen because of the commission — swap
> in any equivalent part.

Links last checked: 2026-11-27.

## Compute & storage

| Qty | Item | Notes | Link |
| --- | --- | --- | --- |
| 1 | Raspberry Pi 5, 8 GB kit | Main compute, runs ROS2 + dashboard. The kit includes the Active Cooler | [buy](https://link.amazon/B0i6q4A5Q) |
| 1 | NVMe HAT for Pi 5 | Bag recording needs the write speed | [buy](https://amzn.to/3QwM5Vm) |
| 1 | NVMe SSD | Any M.2 NVMe drive works; size it for how much scan data you want to hold | [buy](https://amzn.to/4oXC9Bn) |

## Sensor

| Qty | Item | Notes | Link |
| --- | --- | --- | --- |
| 1 | Hesai Pandar 40P lidar | Used units on eBay; check what cable / interface box is included | eBay |
| 1 | RJ45 connectors + crimp tool | For the lidar Ethernet lead | [buy](https://amzn.to/3S9PLgx) |

## Motion — motor, control, bearing

| Qty | Item | Notes | Link |
| --- | --- | --- | --- |
| 1 | Teensy 4.0 (with pins) | Motor control + encoder, talks serial to the Pi | [buy](https://amzn.to/4fQNRLs) |
| 1 | SimpleFOC Mini driver board | Wired to the [TeensyFOC carrier PCB](../electronics/teensy-foc/) | [buy](https://amzn.to/4oEyt73) |
| 1 | 4015 gimbal BLDC motor with magnetic encoder | Turns the head, direct drive. Confirm which encoder your motor ships with; the firmware is set up for an AS5600 | [buy](https://amzn.to/4uONi8N) |
| 1 | Thrust bearing | Carries the head on the base | [buy](https://amzn.to/3QqKNLN) |
| 1 | TeensyFOC carrier PCB | Bare board, fab from [the gerber zip](../electronics/teensy-foc/production/TeensyFOC.zip) | JLCPCB / PCBWay |

## Power

| Qty | Item | Notes | Link |
| --- | --- | --- | --- |
| 1 | Li-ion battery pack, 12 V | Rides inside the head | [buy](https://amzn.to/4uL48Fk) |
| 1 | 12 V → 5 V DC-DC converter | USB output, powers the Pi | [buy](https://amzn.to/3SizzcU) |
| 1 | Toggle switch | Main power | [buy](https://amzn.to/4aEcmbe) |
| 1 | 2.5 A blade fuse | Inline on the battery positive; the link is an assortment kit | [buy](https://amzn.to/4etUC4V) |
| — | Hookup wire | | [buy](https://amzn.to/44p573e) |
| — | Spade connectors | | [buy](https://amzn.to/4vpIOGK) |

## Fasteners & mechanical

| Qty | Item | Notes | Link |
| --- | --- | --- | --- |
| 1 | M2.5 socket head screw kit | Small fasteners | [buy](https://amzn.to/3SCCJrT) |
| 1 | M6 socket head screw kit | Lidar and base mounting | [buy](https://amzn.to/4b1mZ86) |

## Also needed (not linked)

- 3D printer + PETG for the three parts in [../cad/stl/](../cad/stl/)
- Soldering iron, heat-shrink, multimeter
- microSD card for initial Pi imaging
- A tripod and a plate to bolt the base to
