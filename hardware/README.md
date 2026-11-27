# Lumirion — Hardware

Mechanical, electrical, and build documentation for **Lumirion**: a DIY terrestrial laser
scanner. A Raspberry Pi 5 rig turns a Hesai Pandar 40P lidar on a motorized head (Teensy-controlled
gimbal motor + encoder) to capture full-sphere 3D scans from a tripod.

![The scanner on its tripod](docs/images/scanner-photo.jpg)

![Point cloud of a cave passage, coloured by height](docs/images/cave-scan.jpg)

*A cave passage captured with the scanner, coloured by height.*

> **Software is in the same repo:** see the [top-level README](../README.md) —
> ROS2 workspace, web dashboard, deskew tooling and the Teensy firmware.
> This folder is CAD, PCBs, the BOM, and the build guide.

**Start here:** [docs/BUILD_GUIDE.md](docs/BUILD_GUIDE.md) ([PDF](docs/Lumirion_Build_Guide.pdf)) —
what the scanner is, how it works, and what goes into it.

**Build video:** every assembly step is shown on camera on the
[Subterranean Systems YouTube channel](https://youtube.com/@subterraneansystems).

---

## What's here

| Folder | Contents |
| --- | --- |
| [docs/](docs/) | Build guide, assembly notes, wiring/pinouts, images |
| [bom/](bom/) | Full parts list with purchase links, plus a machine-readable CSV |
| [cad/](cad/) | Printed parts — STEP and STL |
| [electronics/](electronics/) | KiCad project and fab-ready production files for the TeensyFOC carrier |

## Quick start

1. Read the overview — [docs/BUILD_GUIDE.md](docs/BUILD_GUIDE.md).
2. Order the parts — [bom/README.md](bom/README.md).
3. Order the motor controller PCB — [electronics/teensy-foc/](electronics/teensy-foc/) has a
   JLCPCB-ready gerber zip.
4. Print the three mechanical parts — [cad/stl/](cad/stl/) (print settings in [cad/README.md](cad/README.md)).
5. Assemble — follow the build video; [docs/ASSEMBLY.md](docs/ASSEMBLY.md) lists the stages and
   the checks before first power-on.
6. Wire it — [docs/WIRING.md](docs/WIRING.md).
7. Flash the Teensy with [the firmware](../firmware/teensy-foc/README.md), then install the
   software — see the
   [install guide](../docs/INSTALL.md).

## How it works

![How the scanner covers a full sphere](docs/images/how-it-works.svg)

The lidar sits on its side, so each of its turns measures a vertical slice. The motor turns the
whole head on the base, sweeping that slice around the vertical axis. The encoder angle lets the
software place every point correctly.

## System overview

![Power and data diagram](docs/images/system-diagram.svg)

## Contributing / remixing

Issues and PRs welcome — especially print-tuning notes, alternate part sources, and fixes to the
wiring docs. If you build one, open an issue with photos.

## License

This `hardware/` folder is licensed **[CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)** — see [LICENSE](LICENSE).

Build one, modify it, share it. In short:

- **BY** — credit this project.
- **NC** — no commercial use. Selling kits, assembled units, or printed parts based on these designs
  needs my permission. Ask — I'm not unreasonable.
- **SA** — if you share a modified design, license it the same way.

- Everything outside this `hardware/` folder (the software) is MIT — see [../LICENSE](../LICENSE).
