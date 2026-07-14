import traceback


from common.isaacsim.bridge.constants import NodeType, GraphName, Topic
from common.isaacsim.bridge.graph import create_graph
from common.isaacsim.bridge.extension import enable_extensions




class BaseBridge:
    """
    IsaacSim ROS2 Bridge基础发布器

    发布:
    - /clock
    - /tf
    - /joint_state
    """


    def __init__(self):
        # 创建对象时立即启用扩展，不需要手动调用 is_enable()
        if not enable_extensions():
            raise RuntimeError("[BaseBridge] 扩展启用失败，无法继续")


    def clock_publisher(self):

        return create_graph(

            graph_path= GraphName.CLOCK,

            evaluator_name= "execution",

            create_nodes=[
                ("OnPlaybackTick", NodeType.ON_PLAYBACK_TICK),
                ("IsaacReadSimTime", NodeType.READ_SIM_TIME),
                ("PublishClock", NodeType.ROS2_PUBLISH_CLOCK)
            ],

            connect=[

                ("OnPlaybackTick.outputs:tick", "PublishClock.inputs:execIn"),
                ("IsaacReadSimTime.outputs:simulationTime", "PublishClock.inputs:timeStamp")
            ],

            set_values=[
                ("PublishClock.inputs:topicName", Topic.CLOCK),
                ("IsaacReadSimTime.inputs:resetOnStop", True)
            ]
        )


    def tf_publisher(self, target_prims):


        return create_graph(

            graph_path=GraphName.TF,

            evaluator_name="execution",

            create_nodes=[

                ("OnPlaybackTick", NodeType.ON_PLAYBACK_TICK),
                ("IsaacReadSimTime", NodeType.READ_SIM_TIME),
                ("PublishTF", NodeType.ROS2_PUBLISH_TF)
            ],

            connect=[
                ("OnPlaybackTick.outputs:tick", "PublishTF.inputs:execIn"),
                ("IsaacReadSimTime.outputs:simulationTime", "PublishTF.inputs:timeStamp")
            ],

            set_values=[
                ("PublishTF.inputs:topicName", Topic.TF),
                ("PublishTF.inputs:targetPrims", target_prims),
                ("IsaacReadSimTime.inputs:resetOnStop", True)
            ]
        )
    
    def joint_state_publisher(self, target_prims):
        

        return create_graph(
            graph_path=GraphName.JOINT_STATE,

            evaluator_name="execution",

            create_nodes=[

                ("OnPlaybackTick", NodeType.ON_PLAYBACK_TICK),
                ("Publisher", NodeType.ROS2_PUBLISH_JOINT_STATE),
            ],

            connect=[
                ("OnPlaybackTick.outputs:tick", "PublishTF.inputs:execIn"),
                ("IsaacReadSimTime.outputs:simulationTime", "PublishTF.inputs:timeStamp")
            ],

            set_values=[
                ("PublishTF.inputs:topicName", Topic.JOINT_STATE),
                ("PublishTF.inputs:targetPrims", target_prims),
                ("IsaacReadSimTime.inputs:resetOnStop", True)
            ]
        )