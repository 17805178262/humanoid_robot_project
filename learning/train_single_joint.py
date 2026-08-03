"""
train_single_joint.py

用 PPO 训练单关节力矩控制策略

使用方式：
    python train/train_single_joint.py

训练过程监控：
    tensorboard --logdir logs/

训练完成后模型保存在：
    models/single_joint_ppo
"""

import sys
import os

# 把 learning/ 目录加入 Python 路径
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from envs.single_joint_env import SingleJointTorqueEnv

from stable_baselines3 import PPO
from stable_baselines3.common.env_util import make_vec_env
from stable_baselines3.common.callbacks import (
    EvalCallback,
    CheckpointCallback,
    BaseCallback,
)
from stable_baselines3.common.monitor import Monitor

import numpy as np


# ==========================================================================
# 自定义回调：每隔一段时间打印训练进度
# ==========================================================================
class ProgressCallback(BaseCallback):
    """
    每隔 N 步打印一次当前平均奖励和步数
    """
    def __init__(self, print_freq=10000, verbose=0):
        super().__init__(verbose)
        self.print_freq = print_freq

    def _on_step(self) -> bool:
        if self.num_timesteps % self.print_freq == 0:
            # 从 Monitor 包装器里读取最近的 episode 奖励
            if len(self.model.ep_info_buffer) > 0:
                mean_reward = np.mean(
                    [ep["r"] for ep in self.model.ep_info_buffer])
                mean_len = np.mean(
                    [ep["l"] for ep in self.model.ep_info_buffer])
                print(f"[Step {self.num_timesteps:>8d}] "
                      f"mean_reward={mean_reward:>8.2f}  "
                      f"mean_ep_len={mean_len:>6.1f}")
        return True  # 返回 True 表示继续训练


# ==========================================================================
# 主训练函数
# ==========================================================================
def train():

    # ------------------------------------------------------------------
    # 1. 创建训练环境
    #
    # make_vec_env 会并行创建多个环境，加速数据采集
    # n_envs=4 表示同时跑 4 个环境
    # ------------------------------------------------------------------
    print("创建训练环境...")

    n_envs = 4

    train_env = make_vec_env(
        SingleJointTorqueEnv,
        n_envs=n_envs,
        seed=42
    )

    # ------------------------------------------------------------------
    # 2. 创建评估环境
    #
    # 训练时定期用这个环境评估策略，
    # 它是单个环境，不并行
    # ------------------------------------------------------------------
    eval_env = Monitor(SingleJointTorqueEnv())

    # ------------------------------------------------------------------
    # 3. 创建 PPO 模型
    #
    # policy="MlpPolicy"：
    #   用全连接神经网络作为策略网络
    #   默认结构是 [64, 64]（两层，每层 64 个神经元）
    #
    # 主要超参数：
    #   learning_rate：学习率，PPO 通常用 3e-4
    #   n_steps：每次更新前采集多少步
    #   batch_size：每次更新的 minibatch 大小
    #   n_epochs：每次更新时对数据重复训练几遍
    #   gamma：折扣因子（0.99 = 更重视长期奖励）
    #   clip_range：PPO 的裁剪范围（核心超参数）
    # ------------------------------------------------------------------
    print("创建 PPO 模型...")

    model = PPO(
        policy="MlpPolicy",
        env=train_env,

        # 学习率
        learning_rate=3e-4,

        # 采集参数
        n_steps=2048,       # 每个 env 采集 2048 步，总共 2048*4=8192 步后更新
        batch_size=64,
        n_epochs=10,

        # 折扣和 GAE
        gamma=0.99,
        gae_lambda=0.95,

        # PPO 裁剪
        clip_range=0.2,

        # 熵奖励（鼓励探索）
        ent_coef=0.01,

        # 日志
        verbose=0,
        tensorboard_log="logs/single_joint/",

        # 随机种子
        seed=42,
    )

    print(f"策略网络结构: {model.policy}")

    # ------------------------------------------------------------------
    # 4. 设置回调函数
    #
    # EvalCallback：
    #   每隔 eval_freq 步评估一次
    #   如果当前策略比历史最好的还好，就保存为 best_model
    #
    # CheckpointCallback：
    #   每隔 save_freq 步保存一次检查点
    #   防止训练意外中断丢失进度
    #
    # ProgressCallback：
    #   每隔 print_freq 步打印一次训练进度
    # ------------------------------------------------------------------
    eval_callback = EvalCallback(
        eval_env,
        best_model_save_path="models/single_joint_best/",
        log_path="logs/single_joint_eval/",
        eval_freq=5000,          # 每 5000 步评估一次
        n_eval_episodes=10,      # 每次评估跑 10 个 episode
        deterministic=True,      # 评估时用确定性策略
        render=False,
        verbose=1,
    )

    checkpoint_callback = CheckpointCallback(
        save_freq=20000,
        save_path="models/checkpoints/",
        name_prefix="single_joint",
        verbose=1,
    )

    progress_callback = ProgressCallback(print_freq=10000)

    # ------------------------------------------------------------------
    # 5. 开始训练
    # ------------------------------------------------------------------
    total_timesteps = 500_000   # 先训 50 万步看看效果

    print(f"\n开始训练,总步数: {total_timesteps:,}")
    print(f"并行环境数: {n_envs}")
    print(f"预计更新次数: {total_timesteps // (n_envs * 2048)}")
    print("-" * 50)

    model.learn(
        total_timesteps=total_timesteps,
        callback=[eval_callback, checkpoint_callback, progress_callback],
        progress_bar=True,
    )

    # ------------------------------------------------------------------
    # 6. 保存最终模型
    # ------------------------------------------------------------------
    os.makedirs("models", exist_ok=True)
    model.save("models/single_joint_ppo")
    print("\n模型已保存到 models/single_joint_ppo.zip")

    # ------------------------------------------------------------------
    # 7. 简单评估
    # ------------------------------------------------------------------
    print("\n评估最终策略...")
    evaluate(model, n_episodes=10)

    train_env.close()
    eval_env.close()


# ==========================================================================
# 评估函数
# ==========================================================================
def evaluate(model, n_episodes=10):
    """
    运行 n 个 episode,统计平均奖励和成功率
    """
    env = SingleJointTorqueEnv()

    episode_rewards = []
    success_count = 0

    for ep in range(n_episodes):
        obs, _ = env.reset()
        total_reward = 0.0
        ep_reached = False

        while True:
            # 用训练好的策略选动作（deterministic=True 不加噪声）
            action, _ = model.predict(obs, deterministic=True)
            obs, reward, terminated, truncated, info = env.step(action)
            total_reward += reward

            if info.get("reached", False):
                ep_reached = True

            if terminated or truncated:
                break

        episode_rewards.append(total_reward)
        if ep_reached:
            success_count += 1

        print(f"  Episode {ep+1:>2d}: "
              f"reward={total_reward:>8.2f}  "
              f"reached={'✅' if ep_reached else '❌'}")

    mean_reward = np.mean(episode_rewards)
    success_rate = success_count / n_episodes * 100

    print(f"\n平均奖励: {mean_reward:.2f}")
    print(f"成功率: {success_rate:.0f}% ({success_count}/{n_episodes})")

    env.close()
    return mean_reward, success_rate


# ==========================================================================
# 入口
# ==========================================================================
if __name__ == "__main__":
    # 创建必要目录
    os.makedirs("models/checkpoints", exist_ok=True)
    os.makedirs("logs", exist_ok=True)

    train()