https://www.youtube.com/watch?v=ViL8DdrDuQI&list=TLPQMjkxMTIwMjYIKPql6zBTKA&index=1&pp=iAQBsAgC
# Lumirion

**A DIY terrestrial laser scanner built around a Hesai Pandar 40P.**

Lumirion is a tripod-mounted 3D scanner you can build yourself. A Raspberry Pi 5 turns a Hesai
Pandar 40P lidar on a motorized head, records the lidar and the head angle together, and turns
them into a full-sphere point cloud of the space around it. You control it from a phone or laptop
over Wi-Fi.

This repository holds the whole project: the printed parts, the motor controller PCB, the parts
list, the build guide, the Teensy firmware, and the software that runs on the Pi.

<p align="center">
  <img src="hardware/docs/images/scanner-spinning.gif" alt="The scanner turning on its tripod" height="290">
  &nbsp;
  <img src="hardware/docs/images/cave-scan.jpg" alt="Point cloud of a cave passage, coloured by height" height="290">
</p>
<p align="center">
  <em>The scanner at work, and a cave passage it captured, coloured by height.</em><br>
  <a href="hardware/docs/images/scanner-spinning.mp4">Watch the clip</a>
</p>

| I want to… | Go to |
|---|---|
| Understand what it is and how it works | [Build guide](hardware/docs/BUILD_GUIDE.md) ([PDF](hardware/docs/Lumirion_Build_Guide.pdf)) |
| Buy the parts | [Bill of materials](hardware/bom/README.md) |
| Print the parts | [CAD](hardware/cad/README.md) |
| Order the PCB | [TeensyFOC carrier](hardware/electronics/teensy-foc/README.md) |
| Wire it | [Wiring and pinouts](hardware/docs/WIRING.md) |
| Flash the Teensy | [Firmware](firmware/teensy-foc/README.md) |
| Install the software | [Install guide](docs/INSTALL.md) |

**Build video:** every assembly step is shown on camera on the
[Subterranean Systems YouTube channel](https://youtube.com/@subterraneansystems).

---

## How it works

![How the scanner covers a full sphere](hardware/docs/images/how-it-works.svg)

The Pandar 40P is a spinning lidar with 40 laser channels. Here it is mounted on its side, so each
of its ten turns per second measures one vertical slice of the room. A gimbal motor turns the
whole head slowly on the base, sweeping that slice around the vertical axis until the scanner has
seen everything around it. A magnetic encoder on the motor reports the head angle the whole time.

The software records the lidar points and the encoder angle against the same clock. Afterwards,
each point is rotated back by the head angle at the instant it was measured (deskewing), which
produces one clean point cloud per tripod position.

## System overview

![Power and data diagram](hardware/docs/images/system-diagram.svg)

Everything rides in the rotating head and runs from one 12 V battery pack, so no cable crosses
the rotating joint. Only the base plate is fixed to the tripod.

| Part | Job |
|---|---|
| Hesai Pandar 40P | The lidar. Sends points to the Pi over Ethernet (UDP). |
| Raspberry Pi 5 + NVMe SSD | Runs the lidar driver, records scans, serves the web dashboard. |
| 4015 gimbal motor with magnetic encoder | Turns the head, direct drive, and measures its angle. |
| SimpleFOC Mini | Motor driver. |
| Teensy 4.0 on the TeensyFOC carrier | Runs the motor control loop and streams the head angle to the Pi. |
| Thrust bearing | Carries the weight of the head on the base. |
| Li-ion pack, switch, fuse, 12 V → 5 V converter | Power. |
| Three printed parts | Head top, head bottom and base. |

## Implementation

### Hardware

<img src="hardware/docs/images/scanner-photo.jpg" alt="The finished scanner on its tripod" width="230" align="right">

- **Mechanical.** A two-part printed head clamps the lidar on its side and holds the electronics,
  battery and motor. The motor's stator bolts into the head; its rotor bolts to the printed base
  through a thrust bearing, so the motor turns the head directly with no gearing. PETG, 15%
  infill. Files and interface dimensions: [hardware/cad/](hardware/cad/README.md).
- **Motor control.** A Teensy 4.0 drives the gimbal motor through a SimpleFOC Mini (three PWM
  lines plus enable) and reads the motor's AS5600 magnetic encoder over I2C. The TeensyFOC carrier
  is a two-layer, through-hole board that gives each of those links a keyed connector:
  [hardware/electronics/teensy-foc/](hardware/electronics/teensy-foc/README.md). The firmware
  runs closed-loop velocity control with SimpleFOC and sends the head angle to the Pi 200 times a
  second: [firmware/teensy-foc/](firmware/teensy-foc/README.md).
- **Power.** Battery → switch → 2.5 A fuse → 12 V rail for the lidar and motor driver, with a
  12 V → 5 V converter for the Pi: [hardware/docs/WIRING.md](hardware/docs/WIRING.md).

<br clear="right">

### Software

```
                    ┌─────────────────────┐
   Hesai Pandar 40P │   HesaiLidar_ROS_2.0  │  (third-party driver,
   (Ethernet/UDP) ──┤   driver node         │   not vendored — see
                    └──────────┬───────────┘   docs/DEPENDENCIES.md)
                               │ /velodyne_points, frame `velodyne`
   Teensy 4.0 ──serial──┐      │
   (motor + encoder,    │      │
    firmware/ in this   │      │
    repo)               ▼      ▼
                    ┌─────────────────────┐
                    │  ros2_ws/src/        │
                    │  encoder_bridge      │  encoder_node, point_cloud_reconstructor
                    │  hmi_bridge          │  sensor orchestration + rosbag2 recorder
                    └──────────┬───────────┘
                               │ in-process rclpy node, /hmi_bridge/cmd
                               ▼
                    ┌─────────────────────┐
                    │  hmi/app.py          │  Flask dashboard, binds 0.0.0.0:3000
                    │  hmi/portal.py       │  captive-portal landing page (field AP)
                    └─────────────────────┘
                               ▲
                     wifi (home network or
                     the rig's own field AP)
```

The Pi runs Ubuntu 24.04 and ROS2 Jazzy. Four pieces do the work:

- **Lidar driver.** Hesai's ROS2 driver publishes the point cloud on `/velodyne_points` (the topic
  and frame names are kept for compatibility; the sensor is a Pandar). It is configured to stamp
  every point with the Pi's own clock, so no PTP or GPS time source is needed.
- **`encoder_bridge`.** Reads the Teensy's serial stream (`timestamp, angle, rpm`) and publishes
  the head angle on `/rotating_platform/joint_state` (stamped, used for deskew),
  `/rotating_platform/angle` and `/rotating_platform/velocity`. It also passes motor start/stop
  commands back to the Teensy.
- **`hmi_bridge`.** The backend. It launches the sensors, owns the rosbag2 recorder, and takes
  commands on `/hmi_bridge/cmd`.
- **`hmi/`.** A Flask dashboard on port 3000: sensor status, motor start/stop, record / verify /
  save / discard, a recordings browser with previews, and shutdown. It does not record directly;
  it sends commands to `hmi_bridge` over ROS2.

Because the lidar points and the encoder samples are stamped by the same clock, lining them up is
a plain interpolation. That shared clock is what makes the deskew work.

**Networking.** The Pi uses two separate networks. `eth0` is a small static subnet
(`192.168.3.100/24`) just for the lidar. `wlan0` carries the dashboard: at boot the scanner joins
a known Wi-Fi network if one is in range, and otherwise starts its own access point with a captive
portal that leads to the dashboard. Details: [docs/HARDWARE_SETUP.md](docs/HARDWARE_SETUP.md).

**Processing.** Scans are saved as rosbag2 (`.mcap`) files on the SSD.
`tools/offline_deskew_pandar.py` reads a bag, interpolates the head angle at each point's
timestamp, rotates the point back about the lidar's Y axis, and writes the finished cloud. The
geometry and timing are written up in [docs/DESKEW_CONTEXT.md](docs/DESKEW_CONTEXT.md).

```bash
pip install mcap mcap-ros2-support numpy
python tools/offline_deskew_pandar.py <bag_dir_or_mcap> [output.npz]
```

## Repo layout

```
Lumirion/
├── README.md                    this file
├── LICENSE                      MIT (software)
├── requirements.txt             Python packages for the dashboard
│
├── hardware/                    everything you build (CC BY-NC-SA 4.0)
│   ├── README.md                hardware overview and quick start
│   ├── LICENSE                  CC BY-NC-SA 4.0
│   ├── docs/
│   │   ├── BUILD_GUIDE.md       what it is, how it works, what goes into it
│   │   ├── Lumirion_Build_Guide.pdf
│   │   ├── ASSEMBLY.md          build stages and pre-power checks
│   │   ├── WIRING.md            power distribution, connectors, Teensy pins
│   │   └── images/              renders and diagrams
│   ├── bom/                     parts list with links, plus CSV
│   ├── cad/
│   │   ├── step/                printed parts, STEP
│   │   └── stl/                 printed parts, STL
│   └── electronics/
│       └── teensy-foc/          KiCad project, gerbers, BOM, STEP
│
├── firmware/
│   └── teensy-foc/              Teensy 4.0 motor and encoder firmware (PlatformIO)
│
├── ros2_ws/
│   ├── src/
│   │   ├── hmi_bridge/          ROS2 pkg: sensor launch orchestration, rosbag2 recorder
│   │   └── encoder_bridge/      ROS2 pkg: Teensy encoder bridge, point cloud reconstructor
│   └── hesai_config/            Pandar 40P launch file, config, numbered bring-up scripts
│
├── hmi/                         Flask web dashboard + captive-portal landing page
├── tools/                       offline processing (deskew)
├── system/                      what the OS needs wired up
│   ├── systemd/                 services: dashboard, bridge, portal, Wi-Fi mode
│   ├── network/                 lidar netplan, captive-portal DNS
│   ├── sysctl.d/                UDP buffer and reverse-path tuning for the lidar
│   ├── udev/                    stable device name for the Teensy
│   └── sbin/                    boot-time Wi-Fi mode selector
│
└── docs/                        software docs
    ├── INSTALL.md               bring-up on a bare Pi 5
    ├── HARDWARE_SETUP.md        networking and platform geometry
    ├── DEPENDENCIES.md          OS, ROS2 and pinned third-party versions
    └── DESKEW_CONTEXT.md        deskew geometry, timestamps, algorithm
```

## Getting started

1. **Read** the [build guide](hardware/docs/BUILD_GUIDE.md).
2. **Order** the parts from the [BOM](hardware/bom/README.md) and the bare
   [TeensyFOC board](hardware/electronics/teensy-foc/README.md).
3. **Print** the head top, head bottom and base from [hardware/cad/stl/](hardware/cad/stl/).
4. **Assemble and wire** it, following the build video, [ASSEMBLY.md](hardware/docs/ASSEMBLY.md)
   and [WIRING.md](hardware/docs/WIRING.md).
5. **Flash the Teensy** with the firmware in [firmware/teensy-foc/](firmware/teensy-foc/README.md).
6. **Install the software** on the Pi with [docs/INSTALL.md](docs/INSTALL.md).
7. **Scan.** Open `http://<pi-address>:3000`, start the motor, record, then run the deskew tool
   on the saved bag.

## What's *not* in this repo

- **Third-party drivers** (Hesai lidar driver + SDK; the IMU driver, optional
  and not needed for static-TLS scanning) — linked, not vendored. See
  `docs/DEPENDENCIES.md` for exact pinned commits.
- **ROS2 / Ubuntu itself** — installed per upstream instructions, see `docs/DEPENDENCIES.md`.
- **Recorded bag data** — that's the rig's output, not the software.
- **Vendor CAD models** (lidar, Pi, motor) — only the printed parts are published.

## License

Two licenses, split by folder:

| What | License |
|---|---|
| Software — everything outside `hardware/` | MIT — see `LICENSE` |
| Hardware — everything in `hardware/` (CAD, PCB, BOM, build guide) | CC BY-NC-SA 4.0 — see `hardware/LICENSE` |

Third-party components under `docs/DEPENDENCIES.md` keep their own licenses.
