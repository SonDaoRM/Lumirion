# TeensyFOC carrier

Carrier PCB for a **Teensy 4.0**. It gives the SimpleFOC Mini motor driver, the motor encoder and
the serial link their own keyed JST connectors, and breaks the remaining Teensy pins out to
sockets.

| | |
| --- | --- |
| Layers | 2 |
| Thickness | 1.6 mm FR4 |
| Dimensions | 39.2 × 52.3 mm |
| Assembly | Hand-soldered — all connectors are through-hole, no SMT |
| Designed in | KiCad 9 |

## Ordering

Upload [production/TeensyFOC.zip](production/TeensyFOC.zip) to JLCPCB/PCBWay and order **bare
boards** — there are no SMT parts, so skip assembly service. Defaults (2-layer, 1.6 mm, HASL) are
fine. Then solder the connectors from the table below.

`TeensyFOC_bom.csv` and `TeensyFOC_positions.csv` are included for anyone who wants machine
placement, but the LCSC part numbers are not filled in.

## Connectors

Pin order is pin 1 first, from the netlist in [production/netlist.ipc](production/netlist.ipc).

| Ref | Type | Pins | Function |
| --- | --- | --- | --- |
| J1, J2 | 2.54 mm socket | 14 each | Teensy 4.0 side rows |
| J3 | 2.54 mm socket | 5 | Teensy 4.0 end row: VBAT, 3.3 V, GND, Program, On/Off (optional) |
| J4 | JST-XH 2.5 mm | 5 | SimpleFOC Mini control: GND, IN1, IN2, IN3, EN |
| J5 | JST-XH 2.5 mm | 4 | Encoder (I2C): 3.3 V, GND, SCL, SDA |
| J6 | JST-XH 2.5 mm | 3 | Serial1: TX1, RX1, GND |
| J8 | JST-XH 2.5 mm | 2 | 5 V in: VIN, GND |
| J7 | 2.54 mm socket | 7 | Breakout: Teensy pins 12, 11, 10, 9, 8, 7, 6 |
| J9 | 2.54 mm socket | 4 | Breakout: Teensy pins 23, 22, 21, 20 |
| J10 | 2.54 mm socket | 5 | Breakout: Teensy pins 17, 16, 15, 14, 13 |
| J11 | 2.54 mm socket | 4 | Breakout: On/Off, Program, 3.3 V, VBAT |

Teensy pin use: `IN1` = 4, `IN2` = 3, `IN3` = 2, `EN` = 5, `SDA` = 18, `SCL` = 19, `RX1` = 0,
`TX1` = 1. `VBAT` here is the Teensy's RTC coin-cell pin, not the scanner's battery.

Off-board wiring: [../../docs/WIRING.md](../../docs/WIRING.md).

## Files

```
kicad/       TeensyFOC.kicad_pro / .kicad_sch / .kicad_pcb  — editable source
production/  TeensyFOC.zip (gerbers) + BOM, designators, positions, IPC netlist
export/      TeensyFOC.step — 3D model for fit checks in CAD
```

<!-- TODO: export a schematic PDF and board renders into export/ so the design is readable
     without KiCad:  File > Plot > PDF  and  View > 3D Viewer > Export current view. -->

## Firmware

The Teensy firmware is linked from the software docs:
[docs/DEPENDENCIES.md](../../../docs/DEPENDENCIES.md).
