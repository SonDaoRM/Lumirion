#!/bin/bash
# HMI startup — source ROS2 + workspace, then launch Flask
source /opt/ros/jazzy/setup.bash
source "$HOME/ros2_ws/install/setup.bash"
exec python3 "$HOME/hmi/app.py"
