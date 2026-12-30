"""Run an isolated, local Gazebo motor and bridge the two control topics."""
from pathlib import Path

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess, Shutdown
from launch.conditions import IfCondition, UnlessCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():
    world = str(Path(get_package_share_directory("motor_lab")) / "motor" / "motor.sdf")
    gui = LaunchConfiguration("gui")
    defaults = {"target": "6.0", "kp": "0.10", "ki": "0.30"}
    return LaunchDescription([
        DeclareLaunchArgument("gui", default_value="false"),
        *[DeclareLaunchArgument(k, default_value=v) for k, v in defaults.items()],
        ExecuteProcess(cmd=["gz", "sim", "-r", "-s", world], condition=UnlessCondition(gui),
                       output="screen", on_exit=Shutdown()),
        ExecuteProcess(cmd=["gz", "sim", "-r", world], condition=IfCondition(gui),
                       output="screen", on_exit=Shutdown()),
        Node(package="ros_gz_bridge", executable="parameter_bridge", arguments=[
            "/motor/state@sensor_msgs/msg/JointState[gz.msgs.Model",
            "/model/motor/joint/shaft/cmd_force@std_msgs/msg/Float64]gz.msgs.Double",
        ], output="screen"),
        Node(package="motor_lab", executable="speed_pi", parameters=[{
            k: ParameterValue(LaunchConfiguration(k), value_type=float) for k in defaults
        }], output="screen"),
    ])
