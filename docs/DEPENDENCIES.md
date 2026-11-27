# Dependencies

Everything in this file is a *dependency* of the scanner — install/clone it
per the instructions here, it is not vendored into this repo.

## OS / platform

- Raspberry Pi 5
- Ubuntu **24.04.3 LTS (Noble)**, 64-bit (arm64)

## ROS2

- **ROS2 Jazzy** — install per the [official docs](https://docs.ros.org/en/jazzy/Installation.html)
- `python3-colcon-common-extensions`

## Lidar driver (not vendored — clone separately)

- [`HesaiTechnology/HesaiLidar_ROS_2.0`](https://github.com/HesaiTechnology/HesaiLidar_ROS_2.0)
  — pinned to commit `e7e112f0809f0eed5e3c81c55a1a0376474db234` (2026-04-27)
  - Ships its own SDK as a submodule: `HesaiLidar_SDK_2.0` at `v2.0.11-15-g9d5dc4f`
    (`9d5dc4fc4ade5be5f6a6ca00e71dd4050b054168`)
  - Build dep: `libpcap-dev`
  - Clone into `ros2_ws/src/HesaiLidar_ROS_2.0` (with `--recurse-submodules`),
    `colcon build`. The pandar40p correction CSVs it ships are referenced by
    absolute path in `ros2_ws/hesai_config/config_pandar40p.yaml` — update
    those paths only if your workspace isn't at `~/ros2_ws`; the launch file
    handles the home directory for you.

## IMU driver (optional — own repo, not vendored)

- [`tthom289/ros2_wheeltec_n100_imu`](https://github.com/tthom289/ros2_wheeltec_n100_imu)
  — `slam_sensors.launch.py` still launches this node, but it's not required
  for static-TLS scanning: the platform doesn't move during a scan, so there's
  no motion to track and nothing downstream consumes `/imu`. Skip cloning it
  and comment out the `wheeltec_n100_imu` `Node(...)` block in
  `ros2_ws/src/hmi_bridge/launch/slam_sensors.launch.py` unless you need it.

## Motor/encoder firmware (in this repo)

- Teensy 4.0 firmware — [`firmware/teensy-foc/`](../firmware/teensy-foc/README.md).
  Talks to `encoder_bridge` over serial (`/dev/ttyTeensy`, stable name
  via `system/udev/99-teensy-encoder.rules`).

## Python (for `hmi/`)

```
Flask==3.1.3
numpy==1.26.4
```
(`rclpy` etc. come from the ROS2 install above, not pip.)

## Portability note

Nothing needs hand-editing for a different username, as long as you keep the layout
from `docs/INSTALL.md` (`~/pi5-scanner`, `~/ros2_ws`, `~/hmi`, `~/rosbags`):

- Python and launch files resolve paths from your home directory.
- `ros2_ws/hesai_config/config_pandar40p.yaml` keeps absolute `/home/cave/...` paths, because
  the Hesai driver needs absolute paths. `hesai_pandar40p.launch.py` swaps in your home
  directory at launch.
- The systemd units keep `User=cave` and `/home/cave/...`. The install step rewrites both
  when it copies them into place.

Two things you do set yourself: the home Wi-Fi name (`HOME_SSID` in
`system/sbin/wifi-mode-selector.sh`) and the field access point's name and password
(`docs/HARDWARE_SETUP.md`).
