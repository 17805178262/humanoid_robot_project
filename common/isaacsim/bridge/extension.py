"""
IsaacSim Extension Utils

负责:
- 获取ExtensionManager
- 启用Extension（带等待机制）
- 禁用Extension
- 查询Extension状态
"""

import time
import omni.kit.app

from common.isaacsim.bridge.constants import REQUIRED_EXTENSIONS


def get_extension_manager():
    """
    获取IsaacSim Extension Manager
    """
    app = omni.kit.app.get_app()
    return app.get_extension_manager()


def wait_for_extension(extension_name, timeout=30.0, interval=0.5):
    """
    等待扩展完全加载
    
    Args:
        extension_name: 扩展名称
        timeout: 最大等待时间（秒）
        interval: 轮询间隔（秒）
    Returns:
        bool: 是否成功加载
    """
    manager = get_extension_manager()
    app = omni.kit.app.get_app()
    
    elapsed = 0.0
    while elapsed < timeout:
        if manager.is_extension_enabled(extension_name):
            print(f"[IsaacSim] ✓ 扩展已就绪: {extension_name} ({elapsed:.1f}s)")
            return True
        
        # 让Isaac Sim处理一帧，推进异步任务
        app.update()
        time.sleep(interval)
        elapsed += interval
        print(f"[IsaacSim] 等待扩展: {extension_name} ({elapsed:.1f}s)...")
    
    print(f"[IsaacSim] ✗ 扩展加载超时: {extension_name}")
    return False


def enable_extensions(extensions=None, wait=True, timeout=30.0):
    """
    启用IsaacSim Extension
    
    Args:
        extensions: 扩展名称列表
        wait: 是否等待扩展完全加载
        timeout: 等待超时时间（秒）
    Returns:
        bool: 是否全部成功
    """
    if extensions is None:
        extensions = REQUIRED_EXTENSIONS

    try:
        manager = get_extension_manager()
        
        for ext_name in extensions:
            print(f"[IsaacSim] 开启扩展: {ext_name}")
            manager.set_extension_enabled_immediate(ext_name, True)
            
            # 等待扩展真正加载完成
            if wait:
                success = wait_for_extension(ext_name, timeout=timeout)
                if not success:
                    print(f"[IsaacSim] ✗ 扩展启用失败: {ext_name}")
                    return False
                    
        return True

    except Exception as e:
        print(f"[IsaacSim] 扩展开启失败: {e}")
        return False


def disable_extensions(extensions=None):
    """
    禁用Extension
    """
    if extensions is None:
        extensions = REQUIRED_EXTENSIONS
        
    manager = get_extension_manager()
    for ext_name in extensions:
        manager.set_extension_enabled_immediate(ext_name, False)
    return True


def is_extension_enabled(extension_name):
    """
    查询Extension是否开启
    """
    manager = get_extension_manager()
    return manager.is_extension_enabled(extension_name)