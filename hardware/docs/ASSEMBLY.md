# Assembly

**The build video is the assembly guide.** Every step is shown on camera, so this page only lists
the stages and the checks worth doing before power goes on.

Build video: _(TODO: paste YouTube link)_

New here? Read [BUILD_GUIDE.md](BUILD_GUIDE.md) first for what the scanner is and how it works.

## Before you start

- [ ] All parts from [../bom/README.md](../bom/README.md) on hand
- [ ] Head top, head bottom and base printed — [../cad/README.md](../cad/README.md)
- [ ] TeensyFOC PCB ordered and headers soldered — [../electronics/teensy-foc/](../electronics/teensy-foc/)

## Stages

1. **Rotating joint.** Mount the 4015 motor in the head bottom, seat the thrust bearing in the
   base, and bolt the base to the motor's rotor. The head should turn freely on the base by hand.
2. **Power.** Battery, switch, fuse and the 12 V → 5 V converter.
3. **Electronics.** Pi 5 with NVMe HAT and cooler, TeensyFOC carrier, SimpleFOC Mini, then the
   motor phases and encoder lead.
4. **Lidar.** Seat the Pandar 40P in the head bottom and connect its power and Ethernet.
5. **Close up.** Fit the head top and check that nothing rubs when the head turns.

Connector-by-connector detail is in [WIRING.md](WIRING.md).

## Before first power-on

- [ ] Fuse fitted, on the battery positive lead
- [ ] Polarity checked at every connector
- [ ] Converter output measured at 5 V **before** the Pi is plugged into it
- [ ] Head turns freely by hand through a full revolution, no cable snagging
- [ ] Base bolted down or held firmly — the head moves as soon as the motor starts

Then install the software:
[install guide](../../docs/INSTALL.md).

## Photos

Drop build photos in [images/](images/) and reference them here.
