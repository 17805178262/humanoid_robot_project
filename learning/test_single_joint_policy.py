"""
test/test_single_joint_policy.py

功能：
    加载训练好的模型
    运行多个 episode
    统计量化指标
    画出关键曲线

使用：
    python test/test_single_joint_policy.py
"""

import sys
import os
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from envs.single_joint_env import SingleJointTorqueEnv
from stable_baselines3 import PPO
import numpy as np
import matplotlib.pyplot as plt

# 负号正常显示
plt.rcParams["axes.unicode_minus"] = False


def test_single_episode(model, env, seed=0, verbose=True):
    """
    跑一个 episode,返回历史数据
    """
    obs, _ = env.reset(seed=seed)

    if verbose:
        print(f"\nInitial state:")
        print(f"  Current angle: {env.q:.4f} rad")
        print(f"  Target angle:  {env.q_target:.4f} rad")
        print(f"  Initial error: {env.q_target - env.q:.4f} rad")

    history = {
        "q":        [],
        "dq":       [],
        "q_target": [],
        "q_error":  [],
        "action":   [],
        "tau_cmd":  [],
        "reward":   [],
    }

    total_reward = 0.0
    steps = []
    step = 0

    if verbose:
        print(f"\n{'Step':>5} | {'Angle':>8} | {'Error':>8} | "
              f"{'Action':>8} | {'Torque':>8} | {'Reward':>8}")
        print("-" * 60)

    while True:
        action, _ = model.predict(obs, deterministic=True)
        obs, reward, terminated, truncated, info = env.step(action)

        total_reward += reward
        steps.append(step)

        history["q"].append(info["q"])
        history["dq"].append(info["dq"])
        history["q_target"].append(env.q_target)
        history["q_error"].append(info["q_error"])
        history["action"].append(float(action[0]))
        history["tau_cmd"].append(info["tau_cmd"])
        history["reward"].append(reward)

        if verbose and step % 20 == 0:
            print(f"{step:>5} | {info['q']:>8.4f} | "
                  f"{info['q_error']:>8.4f} | "
                  f"{float(action[0]):>8.4f} | "
                  f"{info['tau_cmd']:>8.4f} | "
                  f"{reward:>8.4f}")

        step += 1
        if terminated or truncated:
            break

    final_error = abs(history["q_error"][-1])
    reached = final_error < 0.05

    # ------------------------------------------------------------------
    # 计算动作平滑度指标
    #
    # mean_action_delta：
    #   所有相邻两步动作变化量的平均值
    #   越小说明控制越平滑
    #   bang-bang 式控制通常 > 0.5
    #   平滑控制通常 < 0.1
    # ------------------------------------------------------------------
    actions = np.array(history["action"])
    if len(actions) > 1:
        action_deltas = np.abs(np.diff(actions))
        mean_action_delta = float(np.mean(action_deltas))
        max_action_delta  = float(np.max(action_deltas))
    else:
        mean_action_delta = 0.0
        max_action_delta  = 0.0

    if verbose:
        print("-" * 60)
        print(f"\nSummary:")
        print(f"  Total steps:        {step}")
        print(f"  Total reward:       {total_reward:.2f}")
        print(f"  Final error:        {final_error:.4f} rad")
        print(f"  Reached target:     {'YES' if reached else 'NO'}")
        print(f"  Mean |action delta|: {mean_action_delta:.4f}")
        print(f"  Max  |action delta|: {max_action_delta:.4f}")

    result = {
        "total_reward":       total_reward,
        "final_error":        final_error,
        "reached":            reached,
        "mean_action_delta":  mean_action_delta,
        "max_action_delta":   max_action_delta,
        "steps":              steps,
        "history":            history,
    }

    return result


def test_multiple_episodes(model, n_episodes=10):
    """
    跑 N 个 episode,统计量化指标
    """
    env = SingleJointTorqueEnv()

    all_rewards      = []
    all_errors       = []
    all_deltas       = []
    success_count    = 0

    print(f"\n{'='*60}")
    print(f"Running {n_episodes} episodes...")
    print(f"{'='*60}")

    for ep in range(n_episodes):
        result = test_single_episode(
            model, env, seed=ep, verbose=False)

        all_rewards.append(result["total_reward"])
        all_errors.append(result["final_error"])
        all_deltas.append(result["mean_action_delta"])

        if result["reached"]:
            success_count += 1

        status = "YES" if result["reached"] else "NO "
        print(f"  Episode {ep+1:>2d}: "
              f"reward={result['total_reward']:>8.2f}  "
              f"error={result['final_error']:>6.4f}  "
              f"mean_delta={result['mean_action_delta']:>6.4f}  "
              f"reached={status}")

    # ------------------------------------------------------------------
    # 汇总统计
    # ------------------------------------------------------------------
    print(f"\n{'='*60}")
    print(f"Statistics ({n_episodes} episodes):")
    print(f"{'='*60}")
    print(f"  Success rate:        "
          f"{success_count}/{n_episodes} "
          f"({success_count/n_episodes*100:.0f}%)")
    print(f"  Mean reward:         {np.mean(all_rewards):.2f} "
          f"(std={np.std(all_rewards):.2f})")
    print(f"  Mean final error:    {np.mean(all_errors):.4f} rad "
          f"(std={np.std(all_errors):.4f})")
    print(f"  Mean |action delta|: {np.mean(all_deltas):.4f} "
          f"(std={np.std(all_deltas):.4f})")
    print(f"{'='*60}")

    env.close()

    return {
        "rewards":     all_rewards,
        "errors":      all_errors,
        "deltas":      all_deltas,
        "success_rate": success_count / n_episodes,
    }


def plot_history(steps, history):
    """
    Plot key curves from one episode
    """
    time = [s * 0.02 for s in steps]

    fig, axes = plt.subplots(4, 1, figsize=(10, 12))
    fig.suptitle("Single Joint Torque Control - Policy Inference",
                 fontsize=14)

    # ------------------------------------------------------------------
    # Plot 1: Joint Angle Trajectory
    # ------------------------------------------------------------------
    ax1 = axes[0]
    ax1.plot(time, history["q"],
             label="Actual angle (q)", color="blue", linewidth=2)
    ax1.plot(time, history["q_target"],
             label="Target angle",
             color="red", linewidth=2, linestyle="--")
    ax1.set_ylabel("Angle (rad)")
    ax1.set_title("Joint Angle vs Target")
    ax1.legend()
    ax1.grid(True, alpha=0.3)

    # ------------------------------------------------------------------
    # Plot 2: Tracking Error
    # ------------------------------------------------------------------
    ax2 = axes[1]
    ax2.plot(time, [abs(e) for e in history["q_error"]],
             label="|q_error|", color="orange", linewidth=2)
    ax2.axhline(y=0.05, color="green", linestyle="--",
                alpha=0.7, label="Threshold 0.05 rad")
    ax2.set_ylabel("Error (rad)")
    ax2.set_title("Tracking Error Over Time")
    ax2.legend()
    ax2.grid(True, alpha=0.3)

    # ------------------------------------------------------------------
    # Plot 3: Policy Action Output
    # ------------------------------------------------------------------
    ax3 = axes[2]
    ax3.plot(time, history["action"],
             label="Action (normalized torque)", color="purple", linewidth=2)
    ax3.axhline(y=0, color="black", linestyle="-", alpha=0.3)
    ax3.set_ylabel("Action [-1, 1]")
    ax3.set_title("Policy Action Over Time")
    ax3.legend()
    ax3.grid(True, alpha=0.3)

    # ------------------------------------------------------------------
    # Plot 4: Action Smoothness (new)
    # ------------------------------------------------------------------
    ax4 = axes[3]
    actions = np.array(history["action"])
    if len(actions) > 1:
        action_deltas = np.abs(np.diff(actions))
        ax4.plot(time[1:], action_deltas,
                 label="|action_t - action_{t-1}|",
                 color="brown", linewidth=1.5, alpha=0.8)
        ax4.axhline(y=np.mean(action_deltas), color="red",
                    linestyle="--", alpha=0.7,
                    label=f"Mean = {np.mean(action_deltas):.4f}")
    ax4.set_ylabel("|Delta Action|")
    ax4.set_xlabel("Time (s)")
    ax4.set_title("Action Smoothness (lower = smoother)")
    ax4.legend()
    ax4.grid(True, alpha=0.3)

    plt.tight_layout()

    os.makedirs("results", exist_ok=True)
    save_path = "results/single_joint_policy_test.png"
    plt.savefig(save_path, dpi=150, bbox_inches="tight")
    print(f"\nFigure saved: {save_path}")

    plt.show()


def main():
    model_path = "models/single_joint_ppo"

    print(f"Loading model: {model_path}")
    model = PPO.load(model_path)
    print("Model loaded successfully")

    # ------------------------------------------------------------------
    # 1. 单 episode 详细测试 + 画图
    # ------------------------------------------------------------------
    env = SingleJointTorqueEnv()
    result = test_single_episode(model, env, seed=0, verbose=True)
    plot_history(result["steps"], result["history"])
    env.close()

    # ------------------------------------------------------------------
    # 2. 多 episode 统计
    # ------------------------------------------------------------------
    stats = test_multiple_episodes(model, n_episodes=10)


if __name__ == "__main__":
    main()