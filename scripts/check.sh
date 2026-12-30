#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/.."
g++ --version | head -1
python3 -c 'import control, rclpy, sys; print("Python", sys.version.split()[0], "control", control.__version__)'
gz sim --versions
for pkg in ros_gz_bridge gz_ros2_control controller_manager rviz2; do
    ros2 pkg prefix "$pkg"
done
./scripts/build.sh
./scripts/cart.sh
gz sdf -k simulation/motor/motor.sdf
python3 tests/motor_check.py
