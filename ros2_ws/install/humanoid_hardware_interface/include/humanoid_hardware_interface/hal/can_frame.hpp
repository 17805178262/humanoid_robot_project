/**
 * @file    can_frame.hpp
 * @brief   CAN帧数据结构定义
 * @details 这是整个系统中传递CAN数据的统一格式
 *          所有模块（驱动层、关节层、安全层）都使用这个结构体
 *          它不依赖任何厂商库，是纯粹的数据载体
 *
 *          CAN协议基本规则：
 *            - 标准帧ID：11位（0x000 ~ 0x7FF）
 *            - 扩展帧ID：29位
 *            - 每帧最多携带8字节数据
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_HAL_CAN_FRAME_HPP
#define HUMANOID_HARDWARE_INTERFACE_HAL_CAN_FRAME_HPP

// uint8_t, uint32_t 等精确位宽类型
// 硬件通信必须使用精确位宽，不能用 int（不同平台大小不同）
#include <cstdint>

// std::memcpy：复制内存
// 数组不能用 = 赋值，必须用 memcpy
#include <cstring>

// std::string：toString() 的返回类型
#include <string>

// std::ostringstream：拼接字符串，比 sprintf 更安全
#include <sstream>

namespace humanoid_hardware_interface {
namespace hal {

/**
 * @brief CAN帧数据结构
 *
 * 用 struct 而不是 class 的原因：
 *   它只是一个"数据容器"，没有需要保护的内部状态
 *   所有字段都可以被外部直接读写
 *   这种纯数据类型用 struct 是 C++ 的标准惯例
 *
 * 使用示例：
 *   CanFrame frame;
 *   frame.id = 0x201;
 *   frame.data[0] = 0x10;
 *   frame.len = 1;
 *
 *   // 或者用带参数的构造函数
 *   uint8_t buf[] = {0x10, 0x27, 0x00, 0x00};
 *   CanFrame frame2(0x201, buf, 4);
 */
struct CanFrame
{
    /// CAN帧ID
    /// 标准帧用低11位，扩展帧用低29位
    /// 用 uint32_t（32位）存放，两种帧都够用
    /// {0} 是 C++11 的默认初始化语法
    uint32_t id {0};

    /// 数据区，CAN协议规定最多8字节
    /// {} 表示所有元素初始化为0
    uint8_t data[8] {};

    /// 实际使用的数据字节数，范围 0~8
    uint8_t len {0};

    // ------------------------------------------------------------------
    // 构造函数
    // ------------------------------------------------------------------

    /// 默认构造函数
    /// = default 让编译器自动生成
    /// 因为已经用 {0} 和 {} 给了默认值，不需要手写逻辑
    CanFrame() = default;

    /**
     * @brief 带参数的构造函数
     *
     * @param id_    帧ID
     * @param data_  数据指针（指向要复制的原始数据）
     * @param len_   数据长度
     *
     * 安全措施：
     *   - 如果 len_ > 8，截断为8（CAN最多8字节）
     *   - 如果 data_ 是 nullptr，不复制（防止段错误）
     *
     * 使用示例：
     *   uint8_t buf[] = {0x40, 0x00, 0x10, 0x00};
     *   CanFrame frame(0x601, buf, 4);
     */
    CanFrame(uint32_t id_, const uint8_t* data_, uint8_t len_)
    : id(id_), 
    len(0)
    {
        // 限制长度不超过8字节
        const uint8_t safe_len = (len_ <= 8) ? len_ : 8;
        // len = safe_len;

        // 只有数据指针有效且长度 > 0 时才复制
        if (data_ != nullptr && safe_len > 0) {
            std::memcpy(data, data_, safe_len);
        }
    }

    // ------------------------------------------------------------------
    // 工具函数
    // ------------------------------------------------------------------

    /**
     * @brief 转成可读字符串，用于调试打印
     *
     * @return 格式化的字符串
     *
     * 输出示例：
     *   "ID=0x201 LEN=4 DATA=[0x10 0x27 0x0 0x0]"
     *
     * const 表示这个函数不会修改任何成员变量
     */
    std::string toString() const
    {
        std::ostringstream oss;

        // std::hex 让后面的整数以16进制输出
        oss << "ID=0x" << std::hex << id;

        // std::dec 切回10进制
        oss << " LEN=" << std::dec << static_cast<int>(len);

        // 打印每个数据字节
        oss << " DATA=[";
        for (int i = 0; i < len; ++i) {
            // uint8_t 直接输出会被当成字符（ASCII码）
            // static_cast<int> 让它显示为数字
            oss << "0x" << std::hex << static_cast<int>(data[i]);

            // 最后一个字节后面不加空格
            if (i < len - 1) {
                oss << " ";
            }
        }
        oss << "]";

        return oss.str();
    }
};

} // namespace hal
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_HAL_CAN_FRAME_HPP