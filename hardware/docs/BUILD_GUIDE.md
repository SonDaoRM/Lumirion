# Lumirion Build Guide

**A DIY terrestrial laser scanner built around a Hesai Pandar 40P**

Subterranean Systems · Version 1.0 · November 2026

![The finished scanner on a tripod: a two-part printed head holding the lidar on its side](images/scanner-photo.jpg)

> **This guide is the overview.** The build video shows every assembly step on camera, so this
> document stays short: what the scanner is, how it works, what goes into it, and where the files
> are. Build video: [Subterranean Systems on YouTube](https://youtube.com/@subterraneansystems).

## 1. What it is

A terrestrial laser scanner (TLS) is a lidar on a tripod. You set it down, it measures everything
it can see from that one spot, and you get a dense 3D point cloud of the space around it. Move the
tripod, scan again, and the scans can be joined into a map of a whole building, mine or cave.

Commercial TLS units are precise and expensive. Lumirion gets the same style of capture from a
used automotive lidar, a Raspberry Pi and a handful of hobby parts:

- **One battery-powered head.** The lidar, computer, battery and motor all ride in the rotating
  head, so no cable crosses the rotating joint.
- **Phone or laptop control.** The scanner serves its own web dashboard over Wi-Fi. Start the
  motor, record, and review scans from a browser.
- **Open files.** CAD, the motor controller PCB, the parts list and the software are all published.

## 2. How it works

![Diagram: the lidar spins fast on its side, the head turns slowly on the base, and an encoder records the head angle](images/how-it-works.svg)

The Pandar 40P is a spinning lidar with 40 laser channels. On a car it sits upright and sees a
band around the horizon. Here it is mounted **on its side**, so each of its ten turns per second
measures a vertical slice of the room, floor to ceiling and back.

A gimbal motor then turns the whole head slowly on the base. As the head turns, that slice sweeps
around the vertical axis until the scanner has seen the full sphere around it, apart from a blind
cone straight down where the head and tripod are in the way.

A magnetic encoder on the motor reports the head angle the whole time. The software records the
lidar data and the encoder angle together, then uses the angle to rotate every point back to where
it belongs (deskewing). The result is one clean point cloud per tripod position.

![Point cloud of a cave passage, coloured by height](images/cave-scan.jpg)

*A cave passage captured with the scanner, coloured by height.*

## 3. What is inside

| Part | Job |
| --- | --- |
| Hesai Pandar 40P | The lidar. 40 channels, 360° sweep, sends points over Ethernet. |
| Raspberry Pi 5 (8 GB) with NVMe SSD and cooler | Runs the lidar driver, records scans to the SSD, serves the web dashboard. |
| 4015 gimbal motor with magnetic encoder | Turns the head, direct drive, and measures its angle. |
| SimpleFOC Mini | Motor driver for the gimbal motor. |
| Teensy 4.0 on the TeensyFOC carrier | Runs the motor control loop and streams the encoder angle to the Pi. |
| Thrust bearing | Carries the weight of the head on the base. |
| 12 V Li-ion pack, switch, 2.5 A fuse | Power. Everything runs from one pack inside the head. |
| 12 V to 5 V converter | Feeds the Raspberry Pi. |
| Three printed parts | Head top, head bottom and base. |

![Power and data diagram](images/system-diagram.svg)

**Power** runs from the pack through the switch and fuse to a 12 V rail. The lidar and the motor
driver take 12 V; the converter drops it to 5 V for the Pi.

**Data** takes two paths into the Pi: lidar points over Ethernet, and the head angle from the
Teensy over USB serial. The Pi shares its dashboard over Wi-Fi, either on your own network or on an
access point the scanner creates when no known network is in range.

Pinouts and connector assignments are in [WIRING.md](WIRING.md).

## 4. Bill of materials

Amazon links are affiliate links: buying through them supports the channel at no extra cost to
you. Any equivalent part works. The same list, with a machine-readable CSV, is in
the [bom folder](../bom/README.md).

| Item | Qty | Notes | Link |
| --- | --- | --- | --- |
| Hesai Pandar 40P lidar | 1 | Used market | eBay |
| Raspberry Pi 5, 8 GB kit | 1 | Kit includes the Active Cooler | [Amazon](https://link.amazon/B0i6q4A5Q) |
| NVMe HAT for Pi 5 | 1 | | [Amazon](https://amzn.to/3QwM5Vm) |
| NVMe SSD | 1 | Any M.2 NVMe drive works | [Amazon](https://amzn.to/4oXC9Bn) |
| Teensy 4.0 (with pins) | 1 | | [Amazon](https://amzn.to/4fQNRLs) |
| SimpleFOC Mini driver board | 1 | | [Amazon](https://amzn.to/4oEyt73) |
| 4015 gimbal motor with encoder | 1 | Confirm which encoder yours ships with | [Amazon](https://amzn.to/4uONi8N) |
| Thrust bearing | 1 | | [Amazon](https://amzn.to/3QqKNLN) |
| Li-ion battery pack, 12 V | 1 | | [Amazon](https://amzn.to/4uL48Fk) |
| 12 V to 5 V DC-DC converter | 1 | USB output, powers the Pi | [Amazon](https://amzn.to/3SizzcU) |
| Power switch | 1 | | [Amazon](https://amzn.to/4aEcmbe) |
| 2.5 A blade fuse | 1 | Sold as an assortment kit | [Amazon](https://amzn.to/4etUC4V) |
| Hookup wire | as needed | | [Amazon](https://amzn.to/44p573e) |
| Spade connectors | as needed | | [Amazon](https://amzn.to/4vpIOGK) |
| RJ45 connectors and crimp tool | 1 kit | For the lidar's Ethernet lead | [Amazon](https://amzn.to/3S9PLgx) |
| M2.5 socket head screw kit | 1 | Small fasteners | [Amazon](https://amzn.to/3SCCJrT) |
| M6 socket head screw kit | 1 | Lidar and base mounting | [Amazon](https://amzn.to/4b1mZ86) |
| TeensyFOC carrier PCB | 1 | Order bare boards from the gerbers in this repo | [electronics/teensy-foc](../electronics/teensy-foc/) |

**Buying the lidar.** The Pandar 40P is bought used, mostly on eBay. Listings differ in what comes with the sensor (cable, interface box), and a bare
sensor still needs power and Ethernet brought out of its connector. Ask the seller for a photo or
screenshot of the unit producing a point cloud before you pay.

## 5. Printed parts

All three parts are printed in PETG at 15% infill. STEP and STL files are in the [cad folder](../cad/README.md).

| Part | File | Size (mm) | What it does |
| --- | --- | --- | --- |
| Head bottom | `head-bottom_revA` | 130 × 80 × 215 | Main half of the head. The lidar, the motor and the electronics bolt into it. |
| Head top | `head-top_revA` | 130 × 64 × 215 | Closes the head and leaves the lidar's window open. |
| Base | `base_revA` | Ø166 × 11 | Fixed plate. Seats the thrust bearing, bolts to the motor's rotor, and mounts to a tripod plate through four M6 holes. |

The longest part is 215 mm, so check it against your printer's bed before you start.

## 6. Electronics

The only custom board is the **TeensyFOC carrier**, a two-layer, through-hole board that holds the
Teensy 4.0 and gives the motor driver, the encoder and the serial link their own keyed JST
connectors. There are no surface-mount parts: order bare boards from the gerber zip and solder the
headers yourself. Files and the connector table are in
the [electronics folder](../electronics/teensy-foc/README.md).

Everything else is off-the-shelf modules joined with hookup wire and spade connectors.

## 7. Build overview

The video walks through each of these on camera.

1. **Print** the head top, head bottom and base.
2. **Order and solder** the TeensyFOC carrier, then fit the Teensy 4.0.
3. **Build the rotating joint.** Mount the motor in the head bottom, seat the thrust bearing in the
   base, and bolt the base to the motor's rotor.
4. **Fit the power parts.** Battery, switch, fuse and converter. Check the converter's output with
   a multimeter before anything is plugged into it.
5. **Fit the electronics.** Pi 5 with its NVMe HAT and cooler, the TeensyFOC carrier and the
   SimpleFOC Mini, then the motor and encoder leads.
6. **Mount the lidar.** Seat the Pandar 40P in the head bottom and connect its power and Ethernet.
7. **Close the head**, install the software and run a first scan.

## 8. Software

The software is in the same repository as these files:
[github.com/tthom289/Lumirion](https://github.com/tthom289/Lumirion). Its install guide
covers everything from a blank Raspberry Pi to a working dashboard.

- **Firmware:** the Teensy code is a PlatformIO project in the `firmware` folder. Flash it once.
- **Platform:** Ubuntu 24.04 and ROS 2 Jazzy on the Pi 5.
- **Lidar link:** the Pi's Ethernet port talks to the lidar on its own small network, separate
  from Wi-Fi.
- **Dashboard:** open `http://<pi-address>:3000` in a browser to start the motor, record a scan
  and browse recordings.
- **Processing:** scans are saved as ROS 2 bag files. An offline tool combines the lidar data with
  the encoder angle to produce the finished point cloud.

## 9. Safety

- **Battery.** Li-ion packs can deliver dangerous current into a short. Keep the fuse on the
  positive lead close to the pack, and charge only with the charger made for the pack.
- **Rotating head.** The whole head turns when the motor runs. Mount the base firmly and keep
  fingers, hair and loose cables clear before you press start.
- **Laser.** Hesai rates the Pandar 40P as a Class 1 laser product. Do not open or modify the
  sensor.
- **Wiring.** Check polarity at every connector before the first power-on. Reversed polarity can
  destroy the lidar or the Pi instantly.

This is a hobby project shared as-is, with no warranty. You build and operate it at your own risk
and are responsible for following the rules that apply where you use it.

## 10. Files, license and links

- **Everything is in one repository:** [github.com/tthom289/Lumirion](https://github.com/tthom289/Lumirion)
- **Hardware:** the `hardware` folder holds the CAD, the TeensyFOC board, the BOM and these docs.
- **Firmware:** the `firmware` folder holds the Teensy code.
- **Software:** the rest of the repository runs on the Pi.
- **Build video:** [Subterranean Systems on YouTube](https://youtube.com/@subterraneansystems)

Hardware files and this guide are licensed
[CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/): build it, change it and
share it with credit, but ask before selling kits, printed parts or assembled units. The software
is MIT licensed.

Version 1.0, November 2026: first release.
