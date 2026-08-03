"""
core/robot_loader.py — Isaac Sim 5.1
负责：从 URDF / USD 加载机器人，设置位置，设置关节驱动参数
"""

import os
import importlib
import omni.kit.app
from pxr import UsdGeom, UsdPhysics, Gf

try:
    from isaacsim.core.prims import SingleArticulation as Articulation
except ImportError:
    from omni.isaac.core.articulations import Articulation


class RobotLoader:
    """
    机器人加载器

    支持：
      1. 从 URDF 导入（推荐）
      2. 从 USD 加载

    用法：
      loader = RobotLoader(world, stage, cfg)
      robot  = loader.load()
    """

    def __init__(self, world, stage, config):
        """
        参数:
            world  : WorldManager.world
            stage  : omni.usd.get_context().get_stage()
            config : OmegaConf cfg(已 merge scene + robot)
        """
        self.world = world
        self.stage = stage
        self.cfg   = config

        self.robot = None
        self.robot_root_prim_path  = None
        self.articulation_prim_path = None

    # ===========================================================
    # 对外主入口
    # ===========================================================

    def load(self):
        """根据配置自动选择加载方式"""
        urdf_path = self.cfg.robot.get("urdf_path", None)
        usd_path  = self.cfg.robot.get("usd_path",  None)

        if urdf_path is not None:
            return self._load_from_urdf(urdf_path)
        elif usd_path is not None:
            return self._load_from_usd(usd_path)
        else:
            print("[RobotLoader] ✗ 没有配置 urdf_path 或 usd_path")
            return None

    # ===========================================================
    # 方式1：URDF
    # ===========================================================

    def _load_from_urdf(self, urdf_path):

        # ── 路径处理 ──────────────────────────────────────────
        if not os.path.isabs(urdf_path):
            project_root = os.path.dirname(
                os.path.dirname(os.path.abspath(__file__))
            )
            urdf_path = os.path.join(project_root, urdf_path)

        if not os.path.exists(urdf_path):
            print(f"[RobotLoader] ✗ URDF 不存在: {urdf_path}")
            return None

        asset_root = os.path.dirname(urdf_path)
        asset_name = os.path.basename(urdf_path)

        print(f"[RobotLoader] 从 URDF 导入机器人")
        print(f"  URDF      : {urdf_path}")
        print(f"  asset_root: {asset_root}")
        print(f"  asset_name: {asset_name}")

        # ── 启用 URDF 扩展 ────────────────────────────────────
        ext_manager = omni.kit.app.get_app().get_extension_manager()
        ext_manager.set_extension_enabled_immediate(
            "isaacsim.asset.importer.urdf", True
        )

        urdf_importer = importlib.import_module(
            "isaacsim.asset.importer.urdf._urdf"
        )
        urdf_iface = urdf_importer.acquire_urdf_interface()

        # ── ImportConfig ──────────────────────────────────────
        import_config = urdf_importer.ImportConfig()

        import_config.fix_base            = bool(self.cfg.robot.get("fix_base", True))
        import_config.merge_fixed_joints  = False
        import_config.make_default_prim   = False
        import_config.create_physics_scene = False

        # drive type
        drive_type_str = str(self.cfg.robot.get("drive_type", "position"))
        if drive_type_str == "position":
            import_config.default_drive_type = (
                urdf_importer.UrdfJointTargetType.JOINT_DRIVE_POSITION
            )
        elif drive_type_str == "velocity":
            import_config.default_drive_type = (
                urdf_importer.UrdfJointTargetType.JOINT_DRIVE_VELOCITY
            )
        else:
            import_config.default_drive_type = (
                urdf_importer.UrdfJointTargetType.JOINT_DRIVE_NONE
            )

        import_config.default_drive_strength = float(
            self.cfg.robot.get("drive_strength", 1000.0)
        )
        import_config.default_position_drive_damping = float(
            self.cfg.robot.get("drive_damping", 100.0)
        )

        print(f"[RobotLoader] ImportConfig:")
        print(f"  fix_base      : {import_config.fix_base}")
        print(f"  drive_type    : {drive_type_str}")
        print(f"  drive_strength: {import_config.default_drive_strength}")
        print(f"  drive_damping : {import_config.default_position_drive_damping}")

        # ── parse_urdf ────────────────────────────────────────
        parsed_robot = urdf_iface.parse_urdf(
            asset_root, asset_name, import_config
        )
        if parsed_robot is None:
            print("[RobotLoader] ✗ parse_urdf 失败")
            return None
        print("[RobotLoader] ✓ parse_urdf 成功")

        # ── import_robot ──────────────────────────────────────
        returned_path = urdf_iface.import_robot(
            asset_root,
            asset_name,
            parsed_robot,
            import_config,
            "",     # 导入到当前 stage
            True,   # 返回 articulation root 路径
        )
        if not returned_path:
            print("[RobotLoader] ✗ import_robot 没有返回有效路径")
            return None

        self.articulation_prim_path = returned_path
        self.robot_root_prim_path   = self._get_parent_path(returned_path)

        print(f"[RobotLoader] ✓ import_robot 成功")
        print(f"  articulation 路径: {self.articulation_prim_path}")
        print(f"  机器人根路径     : {self.robot_root_prim_path}")

        # ── 设置位置 ──────────────────────────────────────────
        self._set_robot_root_pose()

        # ── 设置关节 drive ────────────────────────────────────
        self.apply_group_drive_gains()

        # ── 创建 Articulation ─────────────────────────────────
        self.robot = self.world.scene.add(
            Articulation(
                prim_path=self.articulation_prim_path,
                name="robot",
            )
        )
        print("[RobotLoader] ✓ Articulation 创建完成")
        return self.robot

    # ===========================================================
    # 方式2：USD
    # ===========================================================

    def _load_from_usd(self, usd_path):

        if not os.path.isabs(usd_path):
            project_root = os.path.dirname(
                os.path.dirname(os.path.abspath(__file__))
            )
            usd_path = os.path.join(project_root, usd_path)

        if not os.path.exists(usd_path):
            print(f"[RobotLoader] ✗ USD 不存在: {usd_path}")
            return None

        prim_path  = "/World/Robot"
        robot_prim = self.stage.DefinePrim(prim_path, "Xform")
        robot_prim.GetReferences().AddReference(usd_path)

        xform = UsdGeom.Xformable(robot_prim)
        xform.ClearXformOpOrder()
        xform.AddTranslateOp().Set(Gf.Vec3d(*self.cfg.robot.position))
        xform.AddRotateXYZOp().Set(Gf.Vec3f(*self.cfg.robot.orientation))

        self.robot_root_prim_path   = prim_path
        self.articulation_prim_path = prim_path

        self.robot = self.world.scene.add(
            Articulation(
                prim_path=self.articulation_prim_path,
                name="robot",
            )
        )
        print(f"[RobotLoader] ✓ 从 USD 加载完成: {usd_path}")
        return self.robot

    # ===========================================================
    # 工具方法
    # ===========================================================

    def _get_parent_path(self, prim_path):
        """
        /hx_robot/base_link  →  /hx_robot
        """
        if not prim_path:
            return None
        parts = prim_path.strip("/").split("/")
        if len(parts) <= 1:
            return prim_path
        return "/" + "/".join(parts[:-1])

    def _set_robot_root_pose(self):
        if not self.robot_root_prim_path:
            return

        root_prim = self.stage.GetPrimAtPath(self.robot_root_prim_path)
        if not root_prim.IsValid():
            print(f"[RobotLoader] ⚠ 根 Prim 无效: {self.robot_root_prim_path}")
            return

        xform = UsdGeom.Xformable(root_prim)
        xform.ClearXformOpOrder()
        xform.AddTranslateOp().Set(Gf.Vec3d(*self.cfg.robot.position))
        xform.AddRotateXYZOp().Set(Gf.Vec3f(*self.cfg.robot.orientation))

        print(f"[RobotLoader] ✓ 机器人位置已设置")
        print(f"  root prim  : {self.robot_root_prim_path}")
        print(f"  position   : {list(self.cfg.robot.position)}")
        print(f"  orientation: {list(self.cfg.robot.orientation)}")

    def apply_group_drive_gains(self):
        if "joint_groups" not in self.cfg:
            print("[RobotLoader] 没有 joint_groups，跳过 drive 设置")
            return

        print("[RobotLoader] 应用分组 drive 参数...")

        for group_name in self.cfg.joint_groups:
            group_cfg  = self.cfg.joint_groups[group_name]
            kp         = float(group_cfg.get("kp", 1000.0))
            kd         = float(group_cfg.get("kd", 100.0))
            joint_names = list(group_cfg.joint_names)

            print(f"  组 [{group_name}] kp={kp} kd={kd} 关节数={len(joint_names)}")

            for joint_name in joint_names:
                ok = self._set_joint_drive_gain(joint_name, kp, kd)
                if not ok:
                    print(f"    ⚠ 没找到关节: {joint_name}")

    def _set_joint_drive_gain(self, joint_name, kp, kd):
        for prim in self.stage.Traverse():
            if prim.GetName() != joint_name:
                continue

            type_name = prim.GetTypeName()
            if "RevoluteJoint" not in type_name and \
               "PhysicsRevoluteJoint" not in type_name:
                continue

            try:
                drive_api = UsdPhysics.DriveAPI.Get(prim, "angular")
                if not drive_api:
                    drive_api = UsdPhysics.DriveAPI.Apply(prim, "angular")

                drive_api.GetStiffnessAttr().Set(float(kp))
                drive_api.GetDampingAttr().Set(float(kd))

                if drive_api.GetMaxForceAttr().IsValid():
                    drive_api.GetMaxForceAttr().Set(1e6)

                print(f"    ✓ {joint_name} kp={kp} kd={kd}")
                return True

            except Exception as e:
                print(f"    ✗ {joint_name} 失败: {e}")
                return False

        return False

    def print_robot_info(self):
        if self.robot is None:
            print("[RobotLoader] 没有机器人对象")
            return

        r = self.robot
        print(f"\n{'='*60}")
        print("机器人信息")
        print(f"{'='*60}")
        print(f"机器人根路径     : {self.robot_root_prim_path}")
        print(f"Articulation路径 : {self.articulation_prim_path}")
        print(f"关节数量 (DOF)   : {r.num_dof}")

        try:
            positions = r.get_joint_positions()
            for i, name in enumerate(r.dof_names):
                pos   = positions[i]
                lower = r.dof_properties['lower'][i]
                upper = r.dof_properties['upper'][i]
                print(
                    f"  [{i:2d}] {name:25s}"
                    f" 当前:{pos:7.3f} rad"
                    f" 范围:[{lower:6.2f}, {upper:6.2f}]"
                )
        except Exception as e:
            print(f"[RobotLoader] 读取关节信息失败: {e}")

        print(f"{'='*60}\n")