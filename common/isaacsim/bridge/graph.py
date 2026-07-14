import traceback
import omni.graph.core as og


def create_graph(graph_path: str, evaluator_name:str, create_nodes: list, connect: list = None, set_values: list = None):
    """
    创建 OmniGraph
        graph_path: 图的名字,
        evaluator_name: 图使用的求值器,
        create_nodes: 当前图需要创建的节点,
        connect: 当前图的节点数据连接规则,
        set_values: 当前图的设置
    """

    # 这里是从仿真中拿图节点的设置属性的常量，为什么拿？防止手动输入字符错误。
    keys = og.Controller.Keys

    try:

        og.Controller.edit(
            # edit方法的参数是多个字典
            # 第一个字典是用来声明graph_path属性，设置图名，可以理解成一个控制器的名字。
            # evaluator_name属性， 设置这个图使用的求值器，execution表示使用，”推送执行模式“ 具体有哪些模式可以百度搜索
            {
                "graph_path": graph_path,
                "evaluator_name": evaluator_name,
            },
            # 第二个是操作字典
            # 设置图要做那些事情，
            {
                # 批量创建图中节点，前面是图中节点名称，后面是节点类型
                keys.CREATE_NODES: create_nodes,

                # 连接操作
                # 前面是源属性字符串，节点名.outputs:属性名
                # 后面是目标属性字符 节点名.inputs:属性名
                # 一个元组就是一个数据流转流程，
                # 简单理解就是前面的节点的一个输出数据，
                # 传输给下一个节点的输入数据
                keys.CONNECT: connect or [],

                # 这也是列表，每个元素是一个元组 (属性全名, 值)
                keys.SET_VALUES: set_values or [],
            },
        )

        return True

    except Exception as e:

        print(f"[Graph] 创建 {graph_path} 失败：{e}")

        traceback.print_exc()

        return False