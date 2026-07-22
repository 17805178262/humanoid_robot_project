"""
description.launch.py

职责：
  1. 发布 /robot_description
  2. 发布 /tf /tf_static
  3. （可选）启动 joint_state_publisher_gui 做模型预览

使用模式：

1. 实机 / ros2_control 模式
   - 不启动 joint_state_publisher_gui
   - /joint_states 由 humanoid_hardware_interface 中的
     joint_state_broadcaster 发布
   - 本模块只负责 robot_state_publisher
   命令：
     ros2 launch humanoid_description description.launch.py use_joint_state_gui:=false

2. 模型预览模式
   - 启动 joint_state_publisher_gui
   - 手动拖动滑块，驱动 URDF 动起来
   命令：
     ros2 launch humanoid_description description.launch.py use_joint_state_gui:=true
"""

import os

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():

    # ------------------------------------------------------------------
    # 包路径
    # ------------------------------------------------------------------
    pkg_path = get_package_share_directory('humanoid_description')

    # ------------------------------------------------------------------
    # Launch 参数
    # ------------------------------------------------------------------
    use_joint_state_gui_arg = DeclareLaunchArgument(
        'use_joint_state_gui',
        default_value='false',
        description=(
            '是否启动 joint_state_publisher_gui。'
            '实机/ros2_control 模式必须设为 false，'
            '否则会和 joint_state_broadcaster 同时发布 /joint_states。'
        )
    )

    use_joint_state_gui = LaunchConfiguration('use_joint_state_gui')

    # ------------------------------------------------------------------
    # 读取 URDF
    # ------------------------------------------------------------------
    urdf_file = os.path.join(pkg_path, 'urdf', 'only_arm.urdf')

    with open(urdf_file, 'r') as f:
        robot_description_content = f.read()

    robot_description = {
        'robot_description': robot_description_content
    }

    # ------------------------------------------------------------------
    # 节点1：robot_state_publisher
    #
    # 职责：
    #   - 读取 URDF
    #   - 订阅 /joint_states
    #   - 发布 /tf /tf_static
    #   - 提供 /robot_description
    #
    # 注意：
    #   它本身不产生 joint_states，
    #   joint_states 要么来自：
    #     1. joint_state_publisher_gui（模型预览模式）
    #     2. joint_state_broadcaster（实机/ros2_control 模式）
    # ------------------------------------------------------------------
    robot_state_publisher_node = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='both',
        parameters=[robot_description],
    )

    # ------------------------------------------------------------------
    # 节点2：joint_state_publisher_gui（可选）
    #
    # 职责：
    #   - 弹出关节滑块 GUI
    #   - 发布 /joint_states
    #
    # 只用于模型预览，不用于实机。
    #
    # 实机模式下绝对不能和 joint_state_broadcaster 同时运行，
    # 否则会出现两个节点同时发布 /joint_states，造成 TF 和状态混乱。
    # ------------------------------------------------------------------
    joint_state_publisher_gui_node = Node(
        package='joint_state_publisher_gui',
        executable='joint_state_publisher_gui',
        name='joint_state_publisher_gui',
        output='both',
        condition=IfCondition(use_joint_state_gui),
    )

    # ------------------------------------------------------------------
    # LaunchDescription
    # ------------------------------------------------------------------
    return LaunchDescription([
        use_joint_state_gui_arg,
        robot_state_publisher_node,
        joint_state_publisher_gui_node,
    ])