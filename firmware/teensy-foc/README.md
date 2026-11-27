# Teensy firmware — platform controller

Firmware for the Teensy 4.0 on the [TeensyFOC carrier](../../hardware/electronics/teensy-foc/README.md).
It spins the head with closed-loop velocity control and streams the head angle to the Pi.

| | |
|---|---|
| Board | Teensy 4.0 |
| Motor | 4015 gimbal motor, 11 pole pairs, direct drive (1:1) |
| Encoder | AS5600 magnetic encoder over I2C |
| Driver | SimpleFOC Mini, 12 V supply |
| Library | [SimpleFOC](https://simplefoc.com) 2.3.4 or newer |

## Build and flash

The project is a standard [PlatformIO](https://platformio.org) project.

```bash
cd firmware/teensy-foc
pio run -t upload
```

On first power-up the firmware runs SimpleFOC's alignment, so the motor twitches for a moment.
It then waits, stopped, for a command.

## Commands

Single characters over USB serial. The dashboard sends these for you.

| Command | What it does |
|---|---|
| `x` | Stop. Cuts motor power immediately. |
| `r` | Static scan: ramps the head between 5 and 15 RPM, 10 seconds each way. |
| `m` | Steady 20 RPM. |
| `s` | Same as `m`. |
| `+` / `-` | Nudge the target speed by 2 RPM (debugging). |

## Output

Encoder frames at 200 Hz, on USB serial and mirrored on Serial1 (230400 baud):

```
$<timestamp_ms>,<angle_deg>,<rpm>*<checksum>
```

- `angle_deg` is the continuous (unwrapped) head angle.
- `checksum` is the XOR of the characters between `$` and `*`, as two hex digits.

Lines starting with `#` are a human-readable status line, printed twice a second.

## Pins

| Signal | Teensy pin |
|---|---|
| Motor phase PWM | 2, 3, 4 |
| Driver enable | 5 |
| Encoder SDA / SCL | 18 / 19 |
| Serial1 RX / TX | 0 / 1 |

These match the TeensyFOC carrier, so nothing needs changing if you use that board.

## Check your encoder

4015 gimbal motors are sold with different magnetic encoders. This firmware is set up for an
**AS5600** (`MagneticSensorI2C(AS5600_I2C)` near the top of `src/main.cpp`). Confirm which
encoder your motor ships with. If it is a different chip, change that one line to the matching
SimpleFOC sensor class before flashing; the rest of the firmware stays the same.

## Tuning

Motor and control settings are at the top of `setup()` in [src/main.cpp](src/main.cpp): supply
voltage, voltage limit, phase resistance and inductance, and the velocity PID gains. Scan speeds
are the constants near the top of the file.
