"""Start a fresh Gazebo session, check actual shaft speed, then stop the launch group."""
import math
import os
import signal
import subprocess
import time

import rclpy
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import JointState

TARGET = 6.0
samples = []


def observe(msg):
    if "shaft" in msg.name:
        i = msg.name.index("shaft")
        if i < len(msg.velocity):
            stamp = msg.header.stamp
            samples.append((stamp.sec + stamp.nanosec * 1e-9, msg.velocity[i]))


def main():
    rclpy.init()
    node = rclpy.create_node("motor_check")
    node.create_subscription(JointState, "/motor/state", observe, qos_profile_sensor_data)
    launch = subprocess.Popen(["./scripts/motor.sh", f"target:={TARGET}"], start_new_session=True)
    try:
        deadline = time.monotonic() + 40
        settled_since = None
        while time.monotonic() < deadline and launch.poll() is None:
            rclpy.spin_once(node, timeout_sec=0.2)
            if not samples:
                continue
            ts, speed = samples[-1]
            if not math.isfinite(speed) or abs(speed - TARGET) > 0.02 * TARGET:
                settled_since = None
            elif settled_since is None:
                settled_since = ts
            elif ts - settled_since >= 0.5:
                print(f"PASS: {len(samples)} samples, {speed:.3f} rad/s, within 2% for 0.5 s", flush=True)
                return
        raise RuntimeError(f"Motor failed to settle. Samples: {len(samples)}, last: {samples[-1:]}")
    finally:
        if launch.poll() is None:
            os.killpg(launch.pid, signal.SIGINT)
            try:
                launch.wait(timeout=10)
            except subprocess.TimeoutExpired:
                os.killpg(launch.pid, signal.SIGKILL)
                launch.wait()
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
