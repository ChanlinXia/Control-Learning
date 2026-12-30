#!/usr/bin/env bash
set -eo pipefail
cd -- "$(dirname -- "$0")/.."
if [[ ! -f ros_ws/install/motor_lab/share/motor_lab/package.bash ]]; then
    ./scripts/build.sh
fi
source ros_ws/install/setup.bash
exec ros2 launch motor_lab motor.launch.py "$@"
