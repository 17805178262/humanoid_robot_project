import omni.graph.core as og
import omni.kit.app
import omni.usd
import traceback


class BaseBridge:
    """ 基础ros通信桥 实现基础话题发布如 /tf, /clock """
    def __init__(self):
        self.exten = [
            'isaacsim.ros2.bridge',
            'isaacsim.core.nodes'
        ]
        self.node_type = [
            'omni.graph.action.OnPlaybackTick',
            'isaacsim.ros2.bridge.ROS2PublishClock',
            'isaacsim.ros2.bridge.ROS2PublishTransformTree',
            'isaacsim.core.nodes.IsaacReadSimulationTime',
            'isaacsim.ros2.bridge.ROS2PublishJointState',
        ]

        # 这里是从仿真中拿图节点的设置属性的常量，为什么拿？防止手动输入字符错误。
        self.keys = og.Controller.keys

        # omni.kit.app.get_app()用于获取当前运行的Kit应用程序的主接口(IApp),这个接口是访问核心功能的入口
        # get_extension_manager()：在获取的IApp实例上调用的方法，用于返回一个ExtensionManager对象
        # ExtensionManager对象的作用:
        #   查询所有扩展
        #   获取扩展配置
        #   获取扩展文件路径
        #   启用/禁用扩展 set_extension_enabled(扩展名，状态)
        self.exten_manager = omni.kit.app.get_app().get_extension_manager()

        self._start_exten()


    # 启用 OmniGraph 所需要的扩展
    def _start_exten(self):
        # 启动bridge桥接扩展
        for exten_name in self.exten:
            self.exten_manager.set_extension_enabled(exten_name, True)


    def clock_publisher(self):

        try:
            og.Controller.edit(
            # 参数是字典
            # graph_path属性，设置图名，可以理解成一个控制器的名字。
            # evaluator_name属性， 设置这个图使用的求值器，execution表示使用，”推送执行模式“
            {'graph_path':'/ClockGraph',
             'evaluator_name':'execution'},

            # 操作字典
            # 设置图要做那些事情，
            {
                # 批量创建图中节点，前面是图中节点名称，后面是节点类型
                self.keys.CREATE_NODES:[
                    ('OnPlaybackTick', 'omni.graph.action.OnPlaybackTick'),
                    ("IsaacReadSimTime",'isaacsim.core.nodes.IsaacReadSimulationTime'),
                    ("PublishClock", 'isaacsim.ros2.bridge.ROS2PublishClock',)
                ],
                # 连接操作
                # 前面是源属性字符串，节点名.outputs:属性名
                # 后面是目标属性字符 节点名.inputs:属性名
                # 一个元组就是一个数据流转流程，
                # 简单理解就是前面的节点的一个输出数据，
                # 传输给下一个节点的输入数据
                self.keys.CONNECT: [
                    # 执行链：每帧 tick 触发 PublishClock
                    ("OnPlaybackTick.outputs:tick",
                    "PublishClock.inputs:execIn"),

                    # 数据链：仿真时间 → 时间戳
                    # IsaacReadSimulationTime 无 execIn，纯数据节点，每帧自动更新
                    ("IsaacReadSimTime.outputs:simulationTime",
                    "PublishClock.inputs:timeStamp"),
                ],
                # 这也是列表，每个元素是一个元组 (属性全名, 值)
                self.keys.SET_VALUES: [
                    ("PublishClock.inputs:topicName", "/clock"),
                    ("IsaacReadSimTime.inputs:resetOnStop", True),
                ]
            })
        except Exception as e:
            
            print(f"[base_bridge] clock 话题发布失败！！！\n 错误信息:{e}")

            # 手动抛出异常位置程序栈
            traceback.print_exc()
            return False
        
        
    def tf_publisher(self, target_prims):
        try:
            og.Controller.edit(
                {'graph_path':'/TFGraph', 'evaluator_name':'execution'},

                {
                    self.keys.CREATE_NODES: [
                        ("OnPlaybackTick", "omni.graph.action.OnPlaybackTick"),
                        ("IsaacReadSimTime", 'isaacsim.core.nodes.IsaacReadSimulationTime'),
                        ("PublishTF", 'isaacsim.ros2.bridge.ROS2PublishTransformTree',)
                    ],

                    self.keys.CONNECT: [
                        # 每帧触发 TF 发布
                        ("OnPlaybackTick.outputs:tick", "PublishTF.inputs:execIn"),

                        # 仿真时间 -> TF 时间戳
                        ("IsaacReadSimTime.outputs:simulationTime", "PublishTF.inputs:timeStamp")
                    ],

                    self.keys.SET_VALUES: [
                        ("PublishTF.inputs:topicName", "/tf"),
                        # 这里是要发布的isaacsim中的哪个点
                        ("PublishTF.inputs:targetPrims", target_prims),
                        ("IsaacReadSimTime.inputs:resetOnStop", True),
                    ]
                }
            )
        except Exception as e:
            print(f"[base_bridge] tf 话题发布失败!!!\n 错误信息:{e}")
            traceback.print_exc()
            return False
        
    
    def joint_state_publisher(self, robot_prim_path):
        try:
            og.Controller.edit(
                {'graph_path': '/JointStateGraph', "evaluator_name": "execution"},

                {
                    self.keys.CREATE_NODES: [
                        ("OnPlaybackTick", "omni.graph.action.OnPlaybackTick"),
                        ("Publisher", 'isaacsim.ros2.bridge.ROS2PublishJointState'),
                    ],

                    self.keys.CONNECT: [
                        ("Publisher.inputs:targetPrim", robot_prim_path),
                        ("Publisher.inputs:topicName",  '/joint_state'),
                    ],

                    self.keys.SET_VALUES: []
                }

            )
        except Exception as e:
            print(f"[base_bridge] 关节状态发布失败!!!\n 错误信息:{e}")
            traceback.print_exc()
            return False