"""
hardware.launch.py

启动 humanoid_hardware_interface 的 ros2_control 链路（当前仅右臂 7 关节）

特点：
  - robot_state_publisher 仍然使用完整机器人 URDF
  - 但 ros2_control 段会在启动时被动态替换成“右臂专用版本”
  - 避免 controller_manager 因为身体/左臂/轮子接口未实现而报错
"""

import os
import re

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import TimerAction
from launch_ros.actions import Node


def generate_launch_description():

    # ------------------------------------------------------------------
    # 路径
    # ------------------------------------------------------------------
    hw_share   = get_package_share_directory('humanoid_hardware_interface')
    desc_share = get_package_share_directory('humanoid_description')

    urdf_path = os.path.join(desc_share, 'urdf', 'v3.urdf')
    robot_yaml_path = os.path.join(
        hw_share, 'config', 'robot.yaml')
    controllers_yaml_path = os.path.join(
        hw_share, 'config', 'ros2_controllers.yaml')

    # ------------------------------------------------------------------
    # 读取 URDF
    # ------------------------------------------------------------------
    with open(urdf_path, 'r') as f:
        urdf_content = f.read()

    # ------------------------------------------------------------------
    # 右臂专用 ros2_control 段
    # ------------------------------------------------------------------
    ros2_control_block = f"""
<ros2_control name="HXRobotSystem" type="system">
  <hardware>
    <plugin>humanoid_hardware_interface/HumanoidSystem</plugin>
    <param name="robot_yaml">{robot_yaml_path}</param>
  </hardware>

  <joint name="Rarm_joint">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
    <state_interface name="effort"/>
  </joint>

  <joint name="Rarm_joint1">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
    <state_interface name="effort"/>
  </joint>

  <joint name="Rarm_joint2">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
    <state_interface name="effort"/>
  </joint>

  <joint name="Rarm_joint3">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
    <state_interface name="effort"/>
  </joint>

  <joint name="Rarm_joint4">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
    <state_interface name="effort"/>
  </joint>

  <joint name="Rarm_joint5">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
    <state_interface name="effort"/>
  </joint>

  <joint name="Rarm_joint6">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
    <state_interface name="effort"/>
  </joint>
</ros2_control>
"""

    # ------------------------------------------------------------------
    # 用正则替换原始 URDF 中的整个 ros2_control 段
    # ------------------------------------------------------------------
    urdf_content = re.sub(
        r"<ros2_control[\s\S]*?</ros2_control>",
        ros2_control_block,
        urdf_content,
        count=1
    )

    robot_description = {'robot_description': urdf_content}

    # ------------------------------------------------------------------
    # 节点
    # ------------------------------------------------------------------

    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='both',
        parameters=[robot_description],
    )

    controller_manager = Node(
        package='controller_manager',
        executable='ros2_control_node',
        name='controller_manager',
        output='both',
        parameters=[
            robot_description,
            controllers_yaml_path,
        ],
    )

    joint_state_broadcaster_spawner = TimerAction(
        period=3.0,
        actions=[
            Node(
                package='controller_manager',
                executable='spawner',
                name='joint_state_broadcaster_spawner',
                arguments=['joint_state_broadcaster'],
                output='both',
            ),
        ],
    )

    right_arm_controller_spawner = TimerAction(
        period=5.0,
        actions=[
            Node(
                package='controller_manager',
                executable='spawner',
                name='right_arm_controller_spawner',
                arguments=['right_arm_controller'],
                output='both',
            ),
        ],
    )

    return LaunchDescription([
        robot_state_publisher,
        controller_manager,
        joint_state_broadcaster_spawner,
        right_arm_controller_spawner,
    ])