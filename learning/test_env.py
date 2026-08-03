# test_env.py

from envs.single_joint_env import SingleJointTorqueEnv
import numpy as np

def test_env():
    env = SingleJointTorqueEnv()

    print("observation_space:", env.observation_space)
    print("action_space:", env.action_space)

    # 重置
    obs, info = env.reset()
    print(f"\n初始观测: {obs}")
    print(f"目标角度: {env.q_target:.4f} rad")
    print(f"初始角度: {env.q:.4f} rad")

    # 随机跑 10 步
    total_reward = 0
    for i in range(100):
        action = env.action_space.sample()
        obs, reward, terminated, truncated, info = env.step(action)
        total_reward += reward
        print(f"step {i+1}: q={info['q']:.4f}, "
              f"q_error={info['q_error']:.4f}, "
              f"tau={info['tau_cmd']:.4f}, "
              f"reward={reward:.4f}")

    print(f"\n10步总奖励: {total_reward:.4f}")
    env.close()

if __name__ == "__main__":
    test_env()