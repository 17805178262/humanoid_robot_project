#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "humanoid_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__humanoid_msgs__msg__MotorStatus() -> *const std::ffi::c_void;
}

#[link(name = "humanoid_msgs__rosidl_generator_c")]
extern "C" {
    fn humanoid_msgs__msg__MotorStatus__init(msg: *mut MotorStatus) -> bool;
    fn humanoid_msgs__msg__MotorStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MotorStatus>, size: usize) -> bool;
    fn humanoid_msgs__msg__MotorStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MotorStatus>);
    fn humanoid_msgs__msg__MotorStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MotorStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<MotorStatus>) -> bool;
}

// Corresponds to humanoid_msgs__msg__MotorStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 电机驱动状态枚举

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorStatus {
    /// 基本信息
    /// 关节名称，如 "right_shoulder_pitch"
    pub joint_name: rosidl_runtime_rs::String,

    /// CANopen 节点ID
    pub node_id: u8,

    /// 驱动状态（见上面枚举）
    pub driver_status: u8,

    /// 实时反馈
    /// 当前位置（弧度）
    pub position: f64,

    /// 当前速度（弧度/秒）
    pub velocity: f64,

    /// 当前力矩（额定千分之一）
    pub effort: f64,

    /// 故障信息
    /// 错误码（0=无错误）
    pub error_code: u16,

    /// 错误码的可读描述
    pub error_message: rosidl_runtime_rs::String,

    /// 通信状态
    /// 是否收到过 TPDO 数据
    pub tpdo_received: bool,

    /// 位置命令发送成功次数
    pub send_success_count: u64,

    /// 位置命令发送失败次数
    pub send_fail_count: u64,

    /// 最近一次位置命令发送是否成功
    pub last_send_ok: bool,

    /// 最近一次发送失败原因
    pub last_send_error_message: rosidl_runtime_rs::String,

}

impl MotorStatus {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DRIVER_UNINITIALIZED: u8 = 0;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DRIVER_OFFLINE: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DRIVER_ONLINE: u8 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DRIVER_FAULT: u8 = 3;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DRIVER_ENABLED: u8 = 4;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DRIVER_RUNNING: u8 = 5;

}


impl Default for MotorStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !humanoid_msgs__msg__MotorStatus__init(&mut msg as *mut _) {
        panic!("Call to humanoid_msgs__msg__MotorStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MotorStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__MotorStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__MotorStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__MotorStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MotorStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MotorStatus where Self: Sized {
  const TYPE_NAME: &'static str = "humanoid_msgs/msg/MotorStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__humanoid_msgs__msg__MotorStatus() }
  }
}


#[link(name = "humanoid_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__humanoid_msgs__msg__LimbStatus() -> *const std::ffi::c_void;
}

#[link(name = "humanoid_msgs__rosidl_generator_c")]
extern "C" {
    fn humanoid_msgs__msg__LimbStatus__init(msg: *mut LimbStatus) -> bool;
    fn humanoid_msgs__msg__LimbStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LimbStatus>, size: usize) -> bool;
    fn humanoid_msgs__msg__LimbStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LimbStatus>);
    fn humanoid_msgs__msg__LimbStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LimbStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<LimbStatus>) -> bool;
}

// Corresponds to humanoid_msgs__msg__LimbStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 肢体状态枚举

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LimbStatus {
    /// 基本信息
    /// 肢体名称，如 "right_arm"
    pub limb_name: rosidl_runtime_rs::String,

    /// 肢体状态（见上面枚举）
    pub limb_status: u8,

    /// 是否已使能
    pub is_enabled: bool,

    /// 故障信息
    /// 是否有电机故障
    pub has_fault: bool,

    /// 是否通信超时
    pub has_communication_timeout: bool,

    /// 是否处于急停
    pub is_emergency_stopped: bool,

    /// 全局急停累计次数
    pub emergency_stop_count: u64,

    /// 每个电机的状态
    pub motors: rosidl_runtime_rs::Sequence<super::super::msg::rmw::MotorStatus>,

    /// 最近一次命令失败的关节名
    pub last_failed_joint: rosidl_runtime_rs::String,

    /// 最近一次命令失败原因
    pub last_failure_reason: rosidl_runtime_rs::String,

}

impl LimbStatus {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const LIMB_UNINITIALIZED: u8 = 0;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const LIMB_OK: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const LIMB_FAULT: u8 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const LIMB_EMERGENCY_STOP: u8 = 3;

}


impl Default for LimbStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !humanoid_msgs__msg__LimbStatus__init(&mut msg as *mut _) {
        panic!("Call to humanoid_msgs__msg__LimbStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LimbStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__LimbStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__LimbStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__LimbStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LimbStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LimbStatus where Self: Sized {
  const TYPE_NAME: &'static str = "humanoid_msgs/msg/LimbStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__humanoid_msgs__msg__LimbStatus() }
  }
}


#[link(name = "humanoid_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__humanoid_msgs__msg__HardwareStatus() -> *const std::ffi::c_void;
}

#[link(name = "humanoid_msgs__rosidl_generator_c")]
extern "C" {
    fn humanoid_msgs__msg__HardwareStatus__init(msg: *mut HardwareStatus) -> bool;
    fn humanoid_msgs__msg__HardwareStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<HardwareStatus>, size: usize) -> bool;
    fn humanoid_msgs__msg__HardwareStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<HardwareStatus>);
    fn humanoid_msgs__msg__HardwareStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<HardwareStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<HardwareStatus>) -> bool;
}

// Corresponds to humanoid_msgs__msg__HardwareStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 整机系统状态枚举

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct HardwareStatus {
    /// 消息头
    pub header: std_msgs::msg::rmw::Header,

    /// 整机状态
    pub robot_name: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub system_status: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub is_emergency_stopped: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub emergency_reason: rosidl_runtime_rs::String,

    /// 全局急停累计次数
    pub emergency_stop_count: u64,

    /// ----------------------------------------------------------
    /// 最近一次故障来源（整机级汇总）
    /// ----------------------------------------------------------
    /// 最近一次故障所在的 limb 名
    pub last_fault_limb: rosidl_runtime_rs::String,

    /// 最近一次故障所在的关节名
    pub last_fault_joint: rosidl_runtime_rs::String,

    /// 最近一次故障原因
    pub last_fault_reason: rosidl_runtime_rs::String,

    /// 每条肢体的状态
    pub limbs: rosidl_runtime_rs::Sequence<super::super::msg::rmw::LimbStatus>,

    /// 统计信息
    pub total_joints: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enabled_joints: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub fault_joints: u32,

}

impl HardwareStatus {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const SYSTEM_UNINITIALIZED: u8 = 0;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const SYSTEM_OK: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const SYSTEM_DEGRADED: u8 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const SYSTEM_EMERGENCY_STOP: u8 = 3;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const SYSTEM_FAULT: u8 = 4;

}


impl Default for HardwareStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !humanoid_msgs__msg__HardwareStatus__init(&mut msg as *mut _) {
        panic!("Call to humanoid_msgs__msg__HardwareStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for HardwareStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__HardwareStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__HardwareStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { humanoid_msgs__msg__HardwareStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for HardwareStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for HardwareStatus where Self: Sized {
  const TYPE_NAME: &'static str = "humanoid_msgs/msg/HardwareStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__humanoid_msgs__msg__HardwareStatus() }
  }
}


