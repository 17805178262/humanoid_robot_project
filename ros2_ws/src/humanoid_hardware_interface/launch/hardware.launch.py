"""
hardware.launch.py

纯硬件版启动文件：
只启动 humanoid_hardware_interface 的 ros2_control 链路，
不负责 TF / robot_description 话题发布。

本 launch 只包含：
  1. controller_manager（ros2_control_node，加载真实硬件插件）
  2. joint_state_broadcaster
  3. right_arm_controller

不包含：
  - robot_state_publisher
  - /tf
  - /tf_static
  - /robot_description topic

说明：
  - controller_manager 仍然需要 robot_description 参数，
    因为 ros2_control 需要从 URDF 中解析 <ros2_control> 标签
  - 但这里只是“内部传参”，不会主动发布 /robot_description topic
  - /tf /tf_static /robot_description 应由 humanoid_description 模块单独负责
"""

import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import TimerAction
from launch_ros.actions import Node


def generate_launch_description():

    # ------------------------------------------------------------------
    # 路径解析
    # ------------------------------------------------------------------

    hw_share = get_package_share_directory('humanoid_hardware_interface')
    desc_share = get_package_share_directory('humanoid_description')

    # 机器人 URDF（这里只加载右臂）
    urdf_path = os.path.join(desc_share, 'urdf', 'only_arm.urdf')

    # robot.yaml：给 HumanoidSystem 使用
    robot_yaml_path = os.path.join(hw_share, 'config', 'robot.yaml')

    # controller_manager 配置
    controllers_yaml_path = os.path.join(
        hw_share, 'config', 'controller', 'ros2_controllers.yaml')

    # right_arm_controller 参数
    right_arm_controller_yaml_path = os.path.join(
        hw_share, 'config', 'controller', 'right_arm_controller.yaml')

    # ------------------------------------------------------------------
    # 读取 URDF，并动态注入真实硬件插件参数
    # ------------------------------------------------------------------

    with open(urdf_path, 'r') as f:
        urdf_content = f.read()

    urdf_content = urdf_content.replace(
        '<plugin>humanoid_hardware_interface/HumanoidSystem</plugin>',
        (
            '<plugin>humanoid_hardware_interface/HumanoidSystem</plugin>\n'
            f'<param name="robot_yaml">{robot_yaml_path}</param>'
        )
    )

    # 注意：
    # 这里仍然要把 URDF 内容作为 robot_description 参数传给 ros2_control_node，
    # 否则 controller_manager 无法解析 <ros2_control> 标签。
    robot_description = {'robot_description': urdf_content}

    # ------------------------------------------------------------------
    # 1. controller_manager（ros2_control_node）
    #
    # 职责：
    #   - 加载 HumanoidSystem 硬件插件
    #   - 管理 controller 生命周期
    #   - 驱动 read()/write() 周期
    # ------------------------------------------------------------------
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

    # ------------------------------------------------------------------
    # 2. joint_state_broadcaster spawner
    #
    # 作用：
    #   - 把 state interface 广播成 /joint_states /dynamic_joint_states
    #
    # 注意：
    #   本模块虽然不发 /tf，
    #   但仍然建议保留 /joint_states，
    #   这样上层或 description 模块中的 robot_state_publisher 可以复用。
    # ------------------------------------------------------------------
    joint_state_broadcaster_spawner = TimerAction(
        period=3.0,
        actions=[
            Node(
                package='controller_manager',
                executable='spawner',
                name='joint_state_broadcaster_spawner',
                arguments=[
                    'joint_state_broadcaster',
                    '--controller-manager', '/controller_manager',
                ],
                output='both',
            ),
        ],
    )

    # ------------------------------------------------------------------
    # 3. right_arm_controller spawner
    #
    # 作用：
    #   - 加载并激活右臂轨迹控制器
    #
    # 参数：
    #   - type 在 ros2_controllers.yaml 里声明
    #   - joints / interfaces 在 right_arm_controller.yaml 中声明
    # ------------------------------------------------------------------
    right_arm_controller_spawner = TimerAction(
        period=6.0,
        actions=[
            Node(
                package='controller_manager',
                executable='spawner',
                name='right_arm_controller_spawner',
                arguments=[
                    'right_arm_controller',
                    '--controller-manager', '/controller_manager',
                    '--param-file', right_arm_controller_yaml_path,
                ],
                output='both',
            ),
        ],
    )

    # ------------------------------------------------------------------
    # LaunchDescription
    # ------------------------------------------------------------------
    return LaunchDescription([
        controller_manager,
        joint_state_broadcaster_spawner,
        right_arm_controller_spawner,
    ])