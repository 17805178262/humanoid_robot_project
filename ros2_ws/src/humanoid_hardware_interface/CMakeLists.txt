# ==========================================================================
# CMakeLists.txt
# ==========================================================================

cmake_minimum_required(VERSION 3.8)
project(humanoid_hardware_interface)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(yaml-cpp REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(HARMONIC_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib/harmonic)

# 厂商库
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
  eu_harmonic eu_canable controlcan cyhcs_log usbcanfd
)

# --------------------------------------------------------------------------
# 协议层
# --------------------------------------------------------------------------
add_library(protocol_lib STATIC
  src/protocol/canopen_protocol.cpp
)
target_include_directories(protocol_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_link_libraries(protocol_lib PUBLIC hal_lib)

# --------------------------------------------------------------------------
# 驱动层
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
  yaml-cpp
)

# --------------------------------------------------------------------------
# 测试程序
# --------------------------------------------------------------------------
set(RPATH_PROP BUILD_RPATH "${HARMONIC_LIB_DIR}")

add_executable(test_can_bus test/test_can_bus.cpp)
target_link_libraries(test_can_bus bringup_lib hal_lib protocol_lib)
set_target_properties(test_can_bus PROPERTIES ${RPATH_PROP})

add_executable(test_protocol test/test_protocol.cpp)
target_link_libraries(test_protocol bringup_lib hal_lib protocol_lib)
set_target_properties(test_protocol PROPERTIES ${RPATH_PROP})

add_executable(test_bringup test/test_bringup.cpp)
target_link_libraries(test_bringup bringup_lib hal_lib protocol_lib)
set_target_properties(test_bringup PROPERTIES ${RPATH_PROP})

add_executable(test_motor_driver test/test_motor_driver.cpp)
target_link_libraries(test_motor_driver
  bringup_lib hal_lib protocol_lib driver_lib)
set_target_properties(test_motor_driver PROPERTIES ${RPATH_PROP})

add_executable(test_motor_driver_safe
  test/test_motor_driver_safe.cpp
)

target_link_libraries(test_motor_driver_safe
  bringup_lib
  hal_lib
  protocol_lib
  driver_lib
)

set_target_properties(test_motor_driver_safe PROPERTIES
  BUILD_RPATH "${HARMONIC_LIB_DIR}"
)

add_executable(test_motor_driver_read
  test/test_motor_driver_read.cpp
)

target_link_libraries(test_motor_driver_read
  bringup_lib
  hal_lib
  protocol_lib
  driver_lib
)

set_target_properties(test_motor_driver_read PROPERTIES
  BUILD_RPATH "${HARMONIC_LIB_DIR}"
)

add_executable(test_motor_driver_motion
  test/test_motor_driver_motion.cpp
)

target_link_libraries(test_motor_driver_motion
  bringup_lib
  hal_lib
  protocol_lib
  driver_lib
)

set_target_properties(test_motor_driver_motion PROPERTIES
  BUILD_RPATH "${HARMONIC_LIB_DIR}"
)

add_executable(test_right_arm
  test/test_right_arm.cpp
)

target_link_libraries(test_right_arm
  bringup_lib
  hal_lib
  protocol_lib
  driver_lib
)

set_target_properties(test_right_arm PROPERTIES
  BUILD_RPATH "${HARMONIC_LIB_DIR}"
)

add_executable(test_limb_controller
  test/test_limb_controller.cpp
)

target_link_libraries(test_limb_controller
  bringup_lib
  hal_lib
  protocol_lib
  driver_lib
  limb_lib
)

set_target_properties(test_limb_controller PROPERTIES
  BUILD_RPATH "${HARMONIC_LIB_DIR}"
)


# --------------------------------------------------------------------------
# 安装
# --------------------------------------------------------------------------
install(DIRECTORY include/ DESTINATION include)

# 安装配置文件
install(
  DIRECTORY config/
  DESTINATION share/${PROJECT_NAME}/config
)

install(
  FILES
    ${HARMONIC_LIB_DIR}/libeu_harmonic.so
    ${HARMONIC_LIB_DIR}/libeu_canable.so
    ${HARMONIC_LIB_DIR}/libcontrolcan.so
    ${HARMONIC_LIB_DIR}/libcyhcs_log.so
    ${HARMONIC_LIB_DIR}/libusbcanfd.so
  DESTINATION lib
)

install(
  TARGETS
    bringup_lib hal_lib protocol_lib driver_lib
    test_can_bus test_protocol test_bringup test_motor_driver
    test_motor_driver_safe test_motor_driver_read test_motor_driver_motion test_right_arm
    limb_lib test_limb_controller
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()