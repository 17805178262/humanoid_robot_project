import os

from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():
    # ─────────────────────────────────────
    # 包路径
    # ─────────────────────────────────────
    pkg_path = get_package_share_directory('humanoid_description')


    # ─────────────────────────────────────
    # 读取 URDF
    # ─────────────────────────────────────
    urdf_file = os.path.join(pkg_path, 'urdf', 'v3.urdf')

    with open(urdf_file, 'r') as f:
        robot_description_content = f.read()
    
    robot_description = {'robot_description': robot_description_content}


    # ─────────────────────────────────────
    # 节点1：robot_state_publisher
    #
    # 作用：
    #   读URDF
    #   发布 /tf /tf_static
    #   发布 /robot_description
    # ─────────────────────────────────────
    robot_state_publisher_node = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='screen',
        parameters=[robot_description],
    )


    # ─────────────────────────────────────
    # 节点2：joint_state_publisher_gui
    #
    # 作用：
    #   弹出滑块窗口
    #   发布 /joint_states
    #   拖动滑块 → 关节动
    # ─────────────────────────────────────
    joint_state_publisher_gui_node = Node(
        package='joint_state_publisher_gui',
        executable='joint_state_publisher_gui',
        name='joint_state_publisher_gui',
        output='screen',
    )

    # ─────────────────────────────────────
    # 返回
    # ─────────────────────────────────────
    return LaunchDescription([
        robot_state_publisher_node,
        joint_state_publisher_gui_node
    ])