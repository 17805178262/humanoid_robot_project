"""
scripts/main.py — Isaac Sim 5.1 统一入口

用法：
    cd ~/humanoid_robot_project/simulation/isaacsim5.1
    ~/isaacsim/python.sh scripts/main.py
"""

import os
import sys
from omegaconf import OmegaConf

# ──────────────────────────────────────────────────────────────
# 路径
# ──────────────────────────────────────────────────────────────
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
BASE_DIR   = os.path.dirname(SCRIPT_DIR)
sys.path.insert(0, BASE_DIR)

# ──────────────────────────────────────────────────────────────
# 1. 读取配置（必须在 SimulationApp 之前）
# ──────────────────────────────────────────────────────────────
scene_cfg_path = os.path.join(BASE_DIR, "config", "scene.yaml")
scene_cfg      = OmegaConf.load(scene_cfg_path)

robot_cfg_path = os.path.join(BASE_DIR, scene_cfg.robot_cfg)
robot_cfg      = OmegaConf.load(robot_cfg_path)

cfg = OmegaConf.merge(scene_cfg, robot_cfg)

print("=" * 60)
print("[Main] 配置加载完成")
print(f"  scene : {scene_cfg_path}")
print(f"  robot : {robot_cfg_path}")
print("=" * 60)

# ──────────────────────────────────────────────────────────────
# 2. 启动 SimulationApp（必须在 omni import 之前）
# ──────────────────────────────────────────────────────────────
from core.app_manager import AppManager

app_manager = AppManager(cfg)

# ──────────────────────────────────────────────────────────────
# 3. SimulationApp 启动后才能 import omni 相关模块
# ──────────────────────────────────────────────────────────────
import omni.usd
from core.world_manager import WorldManager
from core.robot_loader  import RobotLoader

# ──────────────────────────────────────────────────────────────
# 4. 创建世界
# ──────────────────────────────────────────────────────────────
world_manager = WorldManager(cfg, project_root=BASE_DIR)

# ──────────────────────────────────────────────────────────────
# 5. 加载机器人
# ──────────────────────────────────────────────────────────────
stage = omni.usd.get_context().get_stage()

robot_loader = RobotLoader(
    world  = world_manager.world,
    stage  = stage,
    config = cfg,
)
robot = robot_loader.load()

if robot is None:
    print("[Main] ✗ 机器人加载失败")
    app_manager.close()
    sys.exit(1)

# ──────────────────────────────────────────────────────────────
# 6. 重置世界
# ──────────────────────────────────────────────────────────────
world_manager.reset()

# ──────────────────────────────────────────────────────────────
# 7. 打印机器人信息
# ──────────────────────────────────────────────────────────────
robot_loader.print_robot_info()

# ──────────────────────────────────────────────────────────────
# 8. 保存场景
# ──────────────────────────────────────────────────────────────
world_manager.save_scene()

# ──────────────────────────────────────────────────────────────
# 9. 主循环
# ──────────────────────────────────────────────────────────────
print("[Main] ✓ 仿真运行中... Ctrl+C 停止")
print("=" * 60)

try:
    while app_manager.is_running():
        world_manager.step(render=True)
except KeyboardInterrupt:
    print("\n[Main] 用户中断")
finally:
    app_manager.close()
    print("[Main] ✓ 完成")