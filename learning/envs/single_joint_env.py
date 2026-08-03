"""
single_joint_env.py

单关节力矩控制强化学习环境（域随机化 + 动作平滑版）

任务：
    让单个关节在力矩控制下移动到目标角度，并稳定保持

观测空间（7维）：                                    ← 从 6 维改成 7 维
    [q, dq, q_target, q_error, tau_actual, prev_action, phase]

动作空间（1维，连续）：
    action ∈ [-1, 1]，实际力矩 = action * tau_max

域随机化：
    - 动力学参数随机化（inertia / damping）
    - 观测噪声（q / dq）
    - 动作延迟
    - 外部扰动

奖励设计：
    r = -|q_error|
      - 0.1 * |dq|
      - 0.05 * |action|
      - 0.1 * |action - prev_action|              ← 新增：动作平滑惩罚
      + 10.0 (if reached)
"""

import gymnasium as gym
from gymnasium import spaces
import numpy as np


class SingleJointTorqueEnv(gym.Env):

    metadata = {"render_modes": []}

    def __init__(self):
        super().__init__()

        # ------------------------------------------------------------------
        # 环境基本参数
        # ------------------------------------------------------------------
        self.dt        = 0.02    # 控制周期（秒），50Hz
        self.max_steps = 200     # 每回合最大步数（4秒）

        # 关节物理范围
        self.q_min  = -1.57
        self.q_max  =  1.57
        self.dq_max =  10.0

        # 最大允许力矩（归一化用）
        self.tau_max = 1.0

        # 默认动力学参数（会被域随机化覆盖）
        self.inertia = 1.0
        self.damping = 0.1

        # ------------------------------------------------------------------
        # 域随机化参数
        # ------------------------------------------------------------------

        # 动力学参数随机化
        self.randomize_dynamics = True
        self.inertia_range = [0.5, 2.0]
        self.damping_range = [0.02, 0.3]

        # 观测噪声
        self.add_obs_noise = True
        self.q_noise_std   = 0.01    # 角度噪声标准差（rad）
        self.dq_noise_std  = 0.05    # 角速度噪声标准差（rad/s）

        # 动作延迟
        self.add_action_delay  = True
        self.action_delay_steps = 1
        self.action_buffer = []

        # 外部扰动
        self.add_disturbance    = True
        self.disturbance_prob   = 0.02
        self.disturbance_range  = [-0.5, 0.5]

        # ------------------------------------------------------------------
        # 状态变量
        # ------------------------------------------------------------------
        self.q           = 0.0
        self.dq          = 0.0
        self.q_target    = 0.0
        self.tau_actual  = 0.0
        self.step_count  = 0
        self.prev_action = 0.0    # ← 新增：记录上一步动作

        # ------------------------------------------------------------------
        # 观测空间（7 维）                              ← 修改：6→7
        #
        # obs = [q, dq, q_target, q_error, tau_actual, prev_action, phase]
        #
        # 为什么加 prev_action？
        #   1. 环境有动作延迟，当前状态部分取决于之前发出的动作
        #   2. 没有 prev_action 时，策略不知道"管道里还有什么动作没执行"
        #   3. 加上后策略更容易学出平滑控制
        # ------------------------------------------------------------------
        obs_low = np.array([
            self.q_min,        # q
            -self.dq_max,      # dq
            self.q_min,        # q_target
            -2.0 * np.pi,      # q_error
            -self.tau_max,     # tau_actual
            -1.0,              # prev_action     ← 新增
            0.0                # phase
        ], dtype=np.float32)

        obs_high = np.array([
            self.q_max,
            self.dq_max,
            self.q_max,
            2.0 * np.pi,
            self.tau_max,
            1.0,               # prev_action     ← 新增
            1.0
        ], dtype=np.float32)

        self.observation_space = spaces.Box(
            low=obs_low,
            high=obs_high,
            dtype=np.float32
        )

        # ------------------------------------------------------------------
        # 动作空间：归一化力矩 ∈ [-1, 1]
        # ------------------------------------------------------------------
        self.action_space = spaces.Box(
            low=np.array([-1.0], dtype=np.float32),
            high=np.array([1.0], dtype=np.float32),
            dtype=np.float32
        )

    def _get_obs(self):
        """
        组装观测向量（7维）
        """
        q_error = self.q_target - self.q
        phase   = self.step_count / self.max_steps

        # 原始观测
        q_obs  = self.q
        dq_obs = self.dq

        # 观测噪声
        if self.add_obs_noise:
            q_obs  += self.np_random.normal(0, self.q_noise_std)
            dq_obs += self.np_random.normal(0, self.dq_noise_std)

        # 误差用带噪声的观测算
        q_error_obs = self.q_target - q_obs

        return np.array([
            q_obs,
            dq_obs,
            self.q_target,
            q_error_obs,
            self.tau_actual,
            self.prev_action,   # ← 新增
            phase
        ], dtype=np.float32)

    def reset(self, seed=None, options=None):
        super().reset(seed=seed)

        # 随机初始状态
        self.q  = self.np_random.uniform(-0.3, 0.3)
        self.dq = 0.0

        # 随机目标
        self.q_target = self.np_random.uniform(-0.5, 0.5)

        self.tau_actual  = 0.0
        self.step_count  = 0
        self.prev_action = 0.0   # ← 新增：重置上一步动作

        # 动力学参数随机化
        if self.randomize_dynamics:
            self.inertia = self.np_random.uniform(
                self.inertia_range[0], self.inertia_range[1])
            self.damping = self.np_random.uniform(
                self.damping_range[0], self.damping_range[1])
        else:
            self.inertia = 1.0
            self.damping = 0.1

        # 清空动作延迟缓冲区
        self.action_buffer = [0.0] * self.action_delay_steps

        return self._get_obs(), {}

    def step(self, action):
        """
        执行一步
        """
        action = np.clip(action, -1.0, 1.0)
        raw_action = float(action[0])

        # ----------------------------------------------------------
        # 动作延迟
        # ----------------------------------------------------------
        if self.add_action_delay:
            self.action_buffer.append(raw_action)
            delayed_action = self.action_buffer.pop(0)
        else:
            delayed_action = raw_action

        tau_cmd = delayed_action * self.tau_max
        self.tau_actual = tau_cmd

        # ----------------------------------------------------------
        # 外部扰动
        # ----------------------------------------------------------
        disturbance = 0.0
        if self.add_disturbance:
            if self.np_random.random() < self.disturbance_prob:
                disturbance = self.np_random.uniform(
                    self.disturbance_range[0],
                    self.disturbance_range[1])

        # ----------------------------------------------------------
        # 物理仿真
        # ----------------------------------------------------------
        total_torque = tau_cmd + disturbance
        ddq = (total_torque - self.damping * self.dq) / self.inertia
        self.dq = self.dq + ddq * self.dt
        self.q  = self.q + self.dq * self.dt

        # 硬限位
        if self.q < self.q_min or self.q > self.q_max:
            self.q  = np.clip(self.q, self.q_min, self.q_max)
            self.dq = 0.0

        # ----------------------------------------------------------
        # 奖励
        # ----------------------------------------------------------
        q_error = self.q_target - self.q

        # Position error penalty
        r_pos = -abs(q_error)

        # Velocity penalty
        r_vel = -abs(self.dq) * 0.1

        # Action magnitude penalty
        r_tau = -abs(raw_action) * 0.05

        # Action smoothness penalty
        r_smooth = -abs(raw_action - self.prev_action) * 0.5

        reward = r_pos + r_vel + r_tau + r_smooth

        # Reached target bonus (reduced from 10 to 2)
        reached = (abs(q_error) < 0.05) and (abs(self.dq) < 0.1)
        if reached:
            reward += 2.0

            # Extra bonus for being quiet after reaching
            if abs(raw_action) < 0.1:
                reward += 1.0

        # ----------------------------------------------------------
        # 更新 prev_action                     ← 新增
        # ----------------------------------------------------------
        self.prev_action = raw_action

        # ----------------------------------------------------------
        # 终止条件
        # ----------------------------------------------------------
        self.step_count += 1
        terminated = False
        truncated  = (self.step_count >= self.max_steps)

        # ----------------------------------------------------------
        # 额外信息
        # ----------------------------------------------------------
        info = {
            "q":           self.q,
            "dq":          self.dq,
            "q_target":    self.q_target,
            "q_error":     q_error,
            "tau_cmd":     tau_cmd,
            "reached":     reached,
            "inertia":     self.inertia,
            "damping":     self.damping,
            "disturbance": disturbance,
            "prev_action": self.prev_action,     # ← 新增
        }

        return self._get_obs(), reward, terminated, truncated, info