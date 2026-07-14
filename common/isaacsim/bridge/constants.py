"""
Isaac Sim ROS2 Bridge 常量定义
"""

# ==========================
# 需要启动的扩展
# ==========================

REQUIRED_EXTENSIONS = (
    "isaacsim.ros2.bridge",
    "isaacsim.core.nodes",
)



# ==========================
# OmniGraph节点类型
# ==========================

class NodeType:
    ON_PLAYBACK_TICK = "omni.graph.action.OnPlaybackTick"

    READ_SIM_TIME = "isaacsim.core.nodes.IsaacReadSimulationTime"

    ROS2_PUBLISH_CLOCK = "isaacsim.ros2.bridge.ROS2PublishClock"

    ROS2_PUBLISH_TF = "isaacsim.ros2.bridge.ROS2PublishTransformTree"

    ROS2_PUBLISH_JOINT_STATE = "isaacsim.ros2.bridge.ROS2PublishJointState"


# =========================================================
# OmniGraph Name
# =========================================================

class GraphName:
    """
    OmniGraph路径名称

    对应:
    og.Controller.edit({"graph_path": xxx})
    """

    CLOCK = "/ClockGraph"


    TF = "/TFGraph"


    JOINT_STATE = "/JointStateGraph"



# =========================================================
# ROS2 Topic
# =========================================================

class Topic:
    """
    ROS2 Topic名称
    """

    CLOCK = "/clock"


    TF = "/tf"


    JOINT_STATE = "/joint_state"