"""
hardware.launch.py

启动 humanoid_hardware_interface 完整 ros2_control 链路

包含：
  - robot_state_publisher
  - controller_manager（加载真实硬件插件）
  - joint_state_broadcaster
  - right_arm_controller

注意：
  需要 sudo 才能运行（CAN bringup 需要 root 权限）
  运行方式：
    source install/setup.bash
    sudo -E env PATH=$PATH \
      LD_LIBRARY_PATH=$LD_LIBRARY_PATH \
      AMENT_PREFIX_PATH=$AMENT_PREFIX_PATH \
      PYTHONPATH=$PYTHONPATH \
      ros2 launch humanoid_hardware_interface hardware.launch.py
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

    # 包路径
    hw_share    = get_package_share_directory('humanoid_hardware_interface')
    desc_share  = get_package_share_directory('humanoid_description')

    # URDF 文件
    urdf_path = os.path.join(desc_share, 'urdf', 'only_arm.urdf')

    # robot.yaml 路径（安装后的路径）
    robot_yaml_path = os.path.join(
        hw_share, 'config', 'robot.yaml')

    # 控制器配置
    controllers_yaml_path = os.path.join(hw_share, 'config', 'ros2_controllers.yaml')
    
    # 右臂控制器配置
    right_arm_controller_yaml_path = os.path.join(hw_share, 'config', 'right_arm_controller.yaml')

    # ------------------------------------------------------------------
    # 读取 URDF 并动态替换插件
    # ------------------------------------------------------------------

    with open(urdf_path, 'r') as f:
        urdf_content = f.read()

    # 把 fake 插件换成真实硬件插件
    urdf_content = urdf_content.replace(
        '<plugin>humanoid_hardware_interface/HumanoidSystem</plugin>',
        (
            '<plugin>humanoid_hardware_interface/HumanoidSystem</plugin>\n'
            f'<param name="robot_yaml">{robot_yaml_path}</param>'
        )
    )

    robot_description = {'robot_description': urdf_content}

    # ------------------------------------------------------------------
    # 节点定义
    # ------------------------------------------------------------------

    # 1. robot_state_publisher
    #    负责根据 URDF + /joint_states 发布 /tf
    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='both',
        parameters=[robot_description],
    )

    # 2. controller_manager
    #    负责加载硬件接口插件 + 管理所有控制器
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

    # 3. joint_state_broadcaster
    #    延迟 3 秒启动（等待硬件初始化完成）
    #    负责把关节状态发布到 /joint_states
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

    # 4. right_arm_controller
    #    延迟 5 秒启动（等待 joint_state_broadcaster 就绪）
    #    负责接收轨迹命令并控制右臂关节
    # right_arm_controller_spawner = TimerAction(
    #     period=5.0,
    #     actions=[
    #         Node(
    #             package='controller_manager',
    #             executable='spawner',
    #             name='right_arm_controller_spawner',
    #             arguments=[
    #                 'right_arm_controller',
    #                 '--controller-manager', '/controller_manager',
    #                 '--param-file', right_arm_controller_yaml_path,
    #             ],
    #             output='both',
    #         ),
    #     ],
    # )

    right_arm_controller_spawner = TimerAction(
        period=5.0,
        actions=[
            Node(
                package='controller_manager',
                executable='spawner',
                name='right_arm_controller_spawner',
                arguments=["right_arm_controller", right_arm_controller_yaml_path],
                output='both',
            ),
        ],
    )


    # ------------------------------------------------------------------
    # 组装 LaunchDescription
    # ------------------------------------------------------------------

    return LaunchDescription([
        robot_state_publisher,
        controller_manager,
        joint_state_broadcaster_spawner,
        right_arm_controller_spawner,
    ])