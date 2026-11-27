#!/usr/bin/env python3
"""
Hesai Pandar 40P bring-up launch.

Publishes the cloud on /velodyne_points with frame_id 'velodyne' (see
config_pandar40p.yaml) so every downstream consumer — hmi/app.py recorder,
hmi_bridge, ROBIN deskew, TF — uses one consistent topic/frame name.

Run standalone:
    ros2 launch ~/ros2_ws/hesai_config/hesai_pandar40p.launch.py

Included by slam_sensors.launch.py.
"""
import os
import tempfile

from launch import LaunchDescription
from launch_ros.actions import Node

HOME = os.path.expanduser('~')
CONFIG_SRC = os.path.join(HOME, 'ros2_ws', 'hesai_config', 'config_pandar40p.yaml')
RIG_HOME = '/home/cave'  # home directory the paths inside the config were written for


def resolved_config():
    """Return a config whose absolute paths point at this user's home directory.

    The Hesai driver reads the correction-file paths straight from the YAML, so
    they have to be absolute. On the original rig nothing changes. For any other
    user, a copy with the home directory swapped in is written to the temp
    directory and used instead.
    """
    if HOME == RIG_HOME:
        return CONFIG_SRC
    with open(CONFIG_SRC) as f:
        text = f.read()
    out = os.path.join(tempfile.gettempdir(), 'lumirion_config_pandar40p.yaml')
    with open(out, 'w') as f:
        f.write(text.replace(RIG_HOME, HOME))
    return out


def generate_launch_description():
    return LaunchDescription([
        Node(
            namespace='hesai_ros_driver',
            package='hesai_ros_driver',
            executable='hesai_ros_driver_node',
            name='hesai_ros_driver_node',
            output='screen',
            parameters=[{'config_path': resolved_config()}],
        )
    ])
