# ==========================================================================
# CMakeLists.txt
# humanoid_hardware_interface
#
# 当前模块分层：
#   bringup      - CAN 接口系统级准备
#   hal          - CAN 总线收发
#   protocol     - CANopen 协议解析/构造
#   driver       - 单电机驱动
#   safety       - 安全检查器
#   limb         - 单肢体控制器
#   robot        - 整机硬件管理
#   ros2_control - ROS2 控制框架硬件接口插件
# ==========================================================================

cmake_minimum_required(VERSION 3.8)
project(humanoid_hardware_interface)

# --------------------------------------------------------------------------
# 编译选项
# --------------------------------------------------------------------------
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 让所有库默认启用 -fPIC
# 否则 STATIC 库（robot_lib / limb_lib / driver_lib ...）
# 无法安全地被链接进 SHARED 库 humanoid_system_plugin.so
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# --------------------------------------------------------------------------
# 依赖
# --------------------------------------------------------------------------
find_package(ament_cmake REQUIRED)
find_package(yaml-cpp REQUIRED)

find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(controller_manager REQUIRED)
find_package(pluginlib REQUIRED)
find_package(humanoid_msgs REQUIRED)
find_package(std_srvs REQUIRED)

# --------------------------------------------------------------------------
# 头文件目录
# --------------------------------------------------------------------------
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# --------------------------------------------------------------------------
# 厂商库路径
# --------------------------------------------------------------------------
set(HARMONIC_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib/harmonic)

# --------------------------------------------------------------------------
# 导入厂商 .so 库
# --------------------------------------------------------------------------
add_library(eu_harmonic SHARED IMPORTED)
set_target_properties(eu_harmonic PROPERTIES
  IMPORTED_LOCATION ${HARMONIC_LIB_DIR}/libeu_harmonic.so
  IMPORTED_NO_SONAME TRUE
)

add_library(eu_canable SHARED IMPORTED)
set_target_properties(eu_canable PROPERTIES
  IMPORTED_LOCATION ${HARMONIC_LIB_DIR}/libeu_canable.so
  IMPORTED_NO_SONAME TRUE
)

add_library(controlcan SHARED IMPORTED)
set_target_properties(controlcan PROPERTIES
  IMPORTED_LOCATION ${HARMONIC_LIB_DIR}/libcontrolcan.so
  IMPORTED_NO_SONAME TRUE
)

add_library(cyhcs_log SHARED IMPORTED)
set_target_properties(cyhcs_log PROPERTIES
  IMPORTED_LOCATION ${HARMONIC_LIB_DIR}/libcyhcs_log.so
  IMPORTED_NO_SONAME TRUE
)

add_library(usbcanfd SHARED IMPORTED)
set_target_properties(usbcanfd PROPERTIES
  IMPORTED_LOCATION ${HARMONIC_LIB_DIR}/libusbcanfd.so
  IMPORTED_NO_SONAME TRUE
)

# --------------------------------------------------------------------------
# Bringup 层
# --------------------------------------------------------------------------
add_library(bringup_lib STATIC
  src/bringup/can_bringup.cpp
)

target_include_directories(bringup_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# --------------------------------------------------------------------------
# HAL 层
# --------------------------------------------------------------------------
add_library(hal_lib STATIC
  src/hal/can_bus.cpp
)

target_include_directories(hal_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(hal_lib PUBLIC
  eu_harmonic
  eu_canable
  controlcan
  cyhcs_log
  usbcanfd
)

# --------------------------------------------------------------------------
# Protocol 层
# --------------------------------------------------------------------------
add_library(protocol_lib STATIC
  src/protocol/canopen_protocol.cpp
)

target_include_directories(protocol_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(protocol_lib PUBLIC
  hal_lib
)

# --------------------------------------------------------------------------
# Safety 层（挪到 Driver 层之前）
# --------------------------------------------------------------------------
add_library(safety_lib STATIC
  src/safety/safety_checker.cpp
)

target_include_directories(safety_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(safety_lib PUBLIC
  protocol_lib
)

# --------------------------------------------------------------------------
# Driver 层
# --------------------------------------------------------------------------
add_library(driver_lib STATIC
  src/driver/motor_driver.cpp
)

target_include_directories(driver_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(driver_lib PUBLIC
  protocol_lib
  hal_lib
  safety_lib    # ← 新增
)

# --------------------------------------------------------------------------
# Limb 层
# --------------------------------------------------------------------------
add_library(limb_lib STATIC
  src/limb/limb_controller.cpp
  src/limb/limb_config_loader.cpp
)

target_include_directories(limb_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(limb_lib PUBLIC
  bringup_lib
  hal_lib
  protocol_lib
  driver_lib
  safety_lib
  yaml-cpp
)

# --------------------------------------------------------------------------
# Robot 层
# --------------------------------------------------------------------------
add_library(robot_lib STATIC
  src/robot/robot_hardware.cpp
)

target_include_directories(robot_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(robot_lib PUBLIC
  limb_lib
  yaml-cpp
)
# --------------------------------------------------------------------------
# ros2_control 硬件接口插件
# --------------------------------------------------------------------------
add_library(humanoid_system_plugin SHARED
  src/ros2_control/humanoid_system.cpp
)

target_include_directories(humanoid_system_plugin PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# 注意：这里不要用 PUBLIC/PRIVATE/INTERFACE
# 必须保持 plain signature，避免和 ament_target_dependencies 冲突
target_link_libraries(humanoid_system_plugin
  robot_lib
)

ament_target_dependencies(humanoid_system_plugin
  rclcpp
  rclcpp_lifecycle
  hardware_interface
  controller_manager
  pluginlib
  humanoid_msgs
  std_srvs
)

pluginlib_export_plugin_description_file(
  hardware_interface
  humanoid_hardware_interface_plugin.xml
)

set_target_properties(humanoid_system_plugin PROPERTIES
  BUILD_RPATH "${HARMONIC_LIB_DIR}"
)

# --------------------------------------------------------------------------
# 测试程序
# --------------------------------------------------------------------------
set(RPATH_PROP BUILD_RPATH "${HARMONIC_LIB_DIR}")

# 基础 CAN 通信测试
add_executable(test_can_bus
  test/test_can_bus.cpp
)
target_link_libraries(test_can_bus
  hal_lib
)
set_target_properties(test_can_bus PROPERTIES ${RPATH_PROP})

# 协议层测试
add_executable(test_protocol
  test/test_protocol.cpp
)
target_link_libraries(test_protocol
  protocol_lib
)
set_target_properties(test_protocol PROPERTIES ${RPATH_PROP})

# Bringup 测试
add_executable(test_bringup
  test/test_bringup.cpp
)
target_link_libraries(test_bringup
  bringup_lib
  hal_lib
  protocol_lib
)
set_target_properties(test_bringup PROPERTIES ${RPATH_PROP})

# 第一版单电机测试
add_executable(test_motor_driver
  test/test_motor_driver.cpp
)
target_link_libraries(test_motor_driver
  driver_lib
  bringup_lib
)
set_target_properties(test_motor_driver PROPERTIES ${RPATH_PROP})

# 安全版单电机测试（不运动）
add_executable(test_motor_driver_safe
  test/test_motor_driver_safe.cpp
)
target_link_libraries(test_motor_driver_safe
  driver_lib
  bringup_lib
)
set_target_properties(test_motor_driver_safe PROPERTIES ${RPATH_PROP})

# 第二版单电机读接口测试
add_executable(test_motor_driver_read
  test/test_motor_driver_read.cpp
)
target_link_libraries(test_motor_driver_read
  driver_lib
  bringup_lib
)
set_target_properties(test_motor_driver_read PROPERTIES ${RPATH_PROP})

# 单电机小角度运动测试
add_executable(test_motor_driver_motion
  test/test_motor_driver_motion.cpp
)
target_link_libraries(test_motor_driver_motion
  driver_lib
  bringup_lib
)
set_target_properties(test_motor_driver_motion PROPERTIES ${RPATH_PROP})

# 右臂 7 电机测试（旧版）
add_executable(test_right_arm
  test/test_right_arm.cpp
)
target_link_libraries(test_right_arm
  limb_lib
)
set_target_properties(test_right_arm PROPERTIES ${RPATH_PROP})

# LimbController 测试
add_executable(test_limb_controller
  test/test_limb_controller.cpp
)
target_link_libraries(test_limb_controller
  limb_lib
)
set_target_properties(test_limb_controller PROPERTIES ${RPATH_PROP})

# RobotHardware 测试
add_executable(test_robot_hardware
  test/test_robot_hardware.cpp
)
target_link_libraries(test_robot_hardware
  robot_lib
)
set_target_properties(test_robot_hardware PROPERTIES ${RPATH_PROP})


# 力控独立测试
add_executable(test_torque_control
  test/test_torque_control.cpp
)

target_link_libraries(test_torque_control
  driver_lib
  bringup_lib
  safety_lib
  protocol_lib
  hal_lib
)

set_target_properties(test_torque_control PROPERTIES
  ${RPATH_PROP}
)

# --------------------------------------------------------------------------
# 安装
# --------------------------------------------------------------------------

# 头文件
install(
  DIRECTORY include/
  DESTINATION include
)

# 配置文件
install(
  DIRECTORY config/
  DESTINATION share/${PROJECT_NAME}/config
)

# plugin 描述文件
install(
  FILES
    humanoid_hardware_interface_plugin.xml
  DESTINATION share/${PROJECT_NAME}
)

# 厂商 so
install(
  FILES
    ${HARMONIC_LIB_DIR}/libeu_harmonic.so
    ${HARMONIC_LIB_DIR}/libeu_canable.so
    ${HARMONIC_LIB_DIR}/libcontrolcan.so
    ${HARMONIC_LIB_DIR}/libcyhcs_log.so
    ${HARMONIC_LIB_DIR}/libusbcanfd.so
  DESTINATION lib
)
# launch 文件
install(
  DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

# 自己的库和测试程序
install(
  TARGETS
    bringup_lib
    hal_lib
    protocol_lib
    driver_lib
    safety_lib
    limb_lib
    robot_lib
    humanoid_system_plugin
    test_can_bus
    test_protocol
    test_bringup
    test_motor_driver
    test_motor_driver_safe
    test_motor_driver_read
    test_motor_driver_motion
    test_right_arm
    test_limb_controller
    test_robot_hardware
    test_torque_control
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

# --------------------------------------------------------------------------
# 测试
# --------------------------------------------------------------------------
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

# --------------------------------------------------------------------------
# 导出
# --------------------------------------------------------------------------
ament_export_include_directories(include)
ament_export_libraries(humanoid_system_plugin)
ament_export_dependencies(
  hardware_interface
  controller_manager
  pluginlib
  rclcpp
  rclcpp_lifecycle
)

ament_package()