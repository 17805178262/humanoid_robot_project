"""
bringup.launch.py

一键启动人形机器人完整系统

包含：
  1. humanoid_description  → robot_state_publisher（TF + 模型）
  2. humanoid_hardware_interface → ros2_control（硬件 + 控制器）

启动顺序：
  1. description 先启动（提供 /robot_description 和 TF 框架）
  2. hardware 延迟启动（等待 description 就绪）

使用方式（需要 sudo 做 CAN bringup）：
  cd ~/SONG_TEST/ros2_ws
  source install/setup.bash
  sudo -E env PATH=$PATH \
    LD_LIBRARY_PATH=$LD_LIBRARY_PATH \
    AMENT_PREFIX_PATH=$AMENT_PREFIX_PATH \
    PYTHONPATH=$PYTHONPATH \
    ros2 launch humanoid_bringup bringup.launch.py
"""

from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

import os


def generate_launch_description():

    # ------------------------------------------------------------------
    # 包路径
    # ------------------------------------------------------------------
    desc_share = get_package_share_directory('humanoid_description')
    hw_share   = get_package_share_directory('humanoid_hardware_interface')

    # ------------------------------------------------------------------
    # 1. humanoid_description
    #
    # 负责：
    #   - /robot_description
    #   - /tf
    #   - /tf_static
    #
    # 实机模式下 use_joint_state_gui=false
    # /joint_states 由 hardware 模块的 joint_state_broadcaster 提供
    # ------------------------------------------------------------------
    description_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(desc_share, 'launch', 'description.launch.py')
        ),
        launch_arguments={
            'use_joint_state_gui': 'false',
        }.items(),
    )

    # ------------------------------------------------------------------
    # 2. humanoid_hardware_interface
    #
    # 负责：
    #   - ros2_control 硬件插件（HumanoidSystem）
    #   - controller_manager
    #   - joint_state_broadcaster  → /joint_states
    #   - right_arm_controller     → 轨迹控制
    #   - /hardware_status         → 整机状态诊断
    #   - /reset_emergency_stop    → 急停复位 service
    #
    # 延迟 2 秒启动：
    #   等 robot_state_publisher 先起来
    #   虽然不是硬性依赖，但能让启动日志更整齐
    # ------------------------------------------------------------------
    hardware_launch = TimerAction(
        period=2.0,
        actions=[
            IncludeLaunchDescription(
                PythonLaunchDescriptionSource(
                    os.path.join(hw_share, 'launch', 'hardware.launch.py')
                ),
            ),
        ],
    )

    # ------------------------------------------------------------------
    # LaunchDescription
    # ------------------------------------------------------------------
    return LaunchDescription([
        description_launch,
        hardware_launch,
    ])