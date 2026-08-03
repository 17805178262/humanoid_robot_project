"""
core/world_manager.py — Isaac Sim 5.1
负责:World 创建、地面、灯光、reset、step、save
"""

import os
import omni.usd
from pxr import UsdLux, UsdGeom, Gf

try:
    from isaacsim.core.api.world import World
except ImportError:
    from omni.isaac.core.world import World


class WorldManager:
    """
    仿真世界管理

    负责：
      - 创建 World
      - 添加地面
      - 添加灯光
      - reset / step / save_scene
    """

    def __init__(self, config, project_root=None):
        self.config = config
        self.project_root = project_root

        # ──────────────────────────────────────
        # 创建 World
        # ──────────────────────────────────────
        self.world = World(
            stage_units_in_meters=config.world.stage_units,
            physics_dt=config.world.physics_dt,
            rendering_dt=config.world.render_dt,
        )

        hz = int(1.0 / config.world.physics_dt)
        print(f"[WorldManager] ✓ World 创建完成 ({hz} Hz)")

        # ──────────────────────────────────────
        # 添加地面
        # ──────────────────────────────────────
        self.world.scene.add_default_ground_plane(
            z_position=config.ground.z_position,
            name="ground_plane",
            prim_path="/World/GroundPlane",
            static_friction=config.ground.static_friction,
            dynamic_friction=config.ground.dynamic_friction,
            restitution=config.ground.restitution,
        )
        print("[WorldManager] ✓ 地面已添加")

        # ──────────────────────────────────────
        # 获取 stage
        # ──────────────────────────────────────
        self.stage = omni.usd.get_context().get_stage()

        # ──────────────────────────────────────
        # 添加灯光
        # ──────────────────────────────────────
        self._add_lights()

    def _add_lights(self):
        cfg = self.config

        # 穹顶光
        if cfg.lights.dome.enabled:
            dome = UsdLux.DomeLight.Define(
                self.stage, "/World/Lights/DomeLight"
            )
            dome.GetIntensityAttr().Set(cfg.lights.dome.intensity)
            dome.GetColorAttr().Set(Gf.Vec3f(*cfg.lights.dome.color))
            print(f"[WorldManager] ✓ 穹顶光 (强度: {cfg.lights.dome.intensity})")

        # 平行光
        if cfg.lights.distant.enabled:
            distant = UsdLux.DistantLight.Define(
                self.stage, "/World/Lights/DistantLight"
            )
            distant.GetIntensityAttr().Set(cfg.lights.distant.intensity)
            distant.GetColorAttr().Set(Gf.Vec3f(*cfg.lights.distant.color))
            distant.GetAngleAttr().Set(cfg.lights.distant.angle)
            xform = UsdGeom.Xformable(distant.GetPrim())
            xform.AddRotateXYZOp().Set(
                Gf.Vec3f(*cfg.lights.distant.direction)
            )
            print(f"[WorldManager] ✓ 平行光 (强度: {cfg.lights.distant.intensity})")

    def reset(self):
        self.world.reset()
        print("[WorldManager] ✓ 世界已重置")

    def step(self, render=True):
        self.world.step(render=render)

    def save_scene(self, path=None):
        if path is None:
            rel = self.config.paths.scene_save
            path = os.path.join(self.project_root, rel) \
                if self.project_root else rel

        os.makedirs(os.path.dirname(path), exist_ok=True)
        self.stage.GetRootLayer().Export(path)
        print(f"[WorldManager] ✓ 场景已保存: {path}")