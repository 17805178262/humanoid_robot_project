"""
core/app_manager.py — Isaac Sim 5.1
负责：SimulationApp 的启动和关闭
"""

from isaacsim import SimulationApp


class AppManager:
    """
    Isaac Sim Application 管理

    注意：
      必须在所有 omni.* / isaacsim.* 模块 import 之前实例化
    """

    def __init__(self, config):
        sim_cfg = config.simulation

        launch_config = {
            "headless": sim_cfg.headless,
            "width":    sim_cfg.window_width,
            "height":   sim_cfg.window_height,
        }

        self.app = SimulationApp(launch_config)

        print("[AppManager] ✓ SimulationApp 已启动")
        print(f"  headless : {launch_config['headless']}")
        print(f"  size     : {launch_config['width']} x {launch_config['height']}")

    def is_running(self):
        return self.app.is_running()

    def update(self):
        self.app.update()

    def close(self):
        self.app.close()
        print("[AppManager] ✓ SimulationApp 已关闭")