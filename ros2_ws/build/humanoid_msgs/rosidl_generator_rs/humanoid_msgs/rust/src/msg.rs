#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to humanoid_msgs__msg__MotorStatus
/// 电机驱动状态枚举

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorStatus {
    /// 基本信息
    /// 关节名称，如 "right_shoulder_pitch"
    pub joint_name: std::string::String,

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
    pub error_message: std::string::String,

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
    pub last_send_error_message: std::string::String,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::MotorStatus::default())
  }
}

impl rosidl_runtime_rs::Message for MotorStatus {
  type RmwMsg = super::msg::rmw::MotorStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        joint_name: msg.joint_name.as_str().into(),
        node_id: msg.node_id,
        driver_status: msg.driver_status,
        position: msg.position,
        velocity: msg.velocity,
        effort: msg.effort,
        error_code: msg.error_code,
        error_message: msg.error_message.as_str().into(),
        tpdo_received: msg.tpdo_received,
        send_success_count: msg.send_success_count,
        send_fail_count: msg.send_fail_count,
        last_send_ok: msg.last_send_ok,
        last_send_error_message: msg.last_send_error_message.as_str().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        joint_name: msg.joint_name.as_str().into(),
      node_id: msg.node_id,
      driver_status: msg.driver_status,
      position: msg.position,
      velocity: msg.velocity,
      effort: msg.effort,
      error_code: msg.error_code,
        error_message: msg.error_message.as_str().into(),
      tpdo_received: msg.tpdo_received,
      send_success_count: msg.send_success_count,
      send_fail_count: msg.send_fail_count,
      last_send_ok: msg.last_send_ok,
        last_send_error_message: msg.last_send_error_message.as_str().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      joint_name: msg.joint_name.to_string(),
      node_id: msg.node_id,
      driver_status: msg.driver_status,
      position: msg.position,
      velocity: msg.velocity,
      effort: msg.effort,
      error_code: msg.error_code,
      error_message: msg.error_message.to_string(),
      tpdo_received: msg.tpdo_received,
      send_success_count: msg.send_success_count,
      send_fail_count: msg.send_fail_count,
      last_send_ok: msg.last_send_ok,
      last_send_error_message: msg.last_send_error_message.to_string(),
    }
  }
}


// Corresponds to humanoid_msgs__msg__LimbStatus
/// 肢体状态枚举

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LimbStatus {
    /// 基本信息
    /// 肢体名称，如 "right_arm"
    pub limb_name: std::string::String,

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
    pub motors: Vec<super::msg::MotorStatus>,

    /// 最近一次命令失败的关节名
    pub last_failed_joint: std::string::String,

    /// 最近一次命令失败原因
    pub last_failure_reason: std::string::String,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LimbStatus::default())
  }
}

impl rosidl_runtime_rs::Message for LimbStatus {
  type RmwMsg = super::msg::rmw::LimbStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        limb_name: msg.limb_name.as_str().into(),
        limb_status: msg.limb_status,
        is_enabled: msg.is_enabled,
        has_fault: msg.has_fault,
        has_communication_timeout: msg.has_communication_timeout,
        is_emergency_stopped: msg.is_emergency_stopped,
        emergency_stop_count: msg.emergency_stop_count,
        motors: msg.motors
          .into_iter()
          .map(|elem| super::msg::MotorStatus::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
        last_failed_joint: msg.last_failed_joint.as_str().into(),
        last_failure_reason: msg.last_failure_reason.as_str().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        limb_name: msg.limb_name.as_str().into(),
      limb_status: msg.limb_status,
      is_enabled: msg.is_enabled,
      has_fault: msg.has_fault,
      has_communication_timeout: msg.has_communication_timeout,
      is_emergency_stopped: msg.is_emergency_stopped,
      emergency_stop_count: msg.emergency_stop_count,
        motors: msg.motors
          .iter()
          .map(|elem| super::msg::MotorStatus::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
        last_failed_joint: msg.last_failed_joint.as_str().into(),
        last_failure_reason: msg.last_failure_reason.as_str().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      limb_name: msg.limb_name.to_string(),
      limb_status: msg.limb_status,
      is_enabled: msg.is_enabled,
      has_fault: msg.has_fault,
      has_communication_timeout: msg.has_communication_timeout,
      is_emergency_stopped: msg.is_emergency_stopped,
      emergency_stop_count: msg.emergency_stop_count,
      motors: msg.motors
          .into_iter()
          .map(super::msg::MotorStatus::from_rmw_message)
          .collect(),
      last_failed_joint: msg.last_failed_joint.to_string(),
      last_failure_reason: msg.last_failure_reason.to_string(),
    }
  }
}


// Corresponds to humanoid_msgs__msg__HardwareStatus
/// 整机系统状态枚举

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct HardwareStatus {
    /// 消息头
    pub header: std_msgs::msg::Header,

    /// 整机状态
    pub robot_name: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub system_status: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub is_emergency_stopped: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub emergency_reason: std::string::String,

    /// 全局急停累计次数
    pub emergency_stop_count: u64,

    /// ----------------------------------------------------------
    /// 最近一次故障来源（整机级汇总）
    /// ----------------------------------------------------------
    /// 最近一次故障所在的 limb 名
    pub last_fault_limb: std::string::String,

    /// 最近一次故障所在的关节名
    pub last_fault_joint: std::string::String,

    /// 最近一次故障原因
    pub last_fault_reason: std::string::String,

    /// 每条肢体的状态
    pub limbs: Vec<super::msg::LimbStatus>,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::HardwareStatus::default())
  }
}

impl rosidl_runtime_rs::Message for HardwareStatus {
  type RmwMsg = super::msg::rmw::HardwareStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        robot_name: msg.robot_name.as_str().into(),
        system_status: msg.system_status,
        is_emergency_stopped: msg.is_emergency_stopped,
        emergency_reason: msg.emergency_reason.as_str().into(),
        emergency_stop_count: msg.emergency_stop_count,
        last_fault_limb: msg.last_fault_limb.as_str().into(),
        last_fault_joint: msg.last_fault_joint.as_str().into(),
        last_fault_reason: msg.last_fault_reason.as_str().into(),
        limbs: msg.limbs
          .into_iter()
          .map(|elem| super::msg::LimbStatus::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
        total_joints: msg.total_joints,
        enabled_joints: msg.enabled_joints,
        fault_joints: msg.fault_joints,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        robot_name: msg.robot_name.as_str().into(),
      system_status: msg.system_status,
      is_emergency_stopped: msg.is_emergency_stopped,
        emergency_reason: msg.emergency_reason.as_str().into(),
      emergency_stop_count: msg.emergency_stop_count,
        last_fault_limb: msg.last_fault_limb.as_str().into(),
        last_fault_joint: msg.last_fault_joint.as_str().into(),
        last_fault_reason: msg.last_fault_reason.as_str().into(),
        limbs: msg.limbs
          .iter()
          .map(|elem| super::msg::LimbStatus::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      total_joints: msg.total_joints,
      enabled_joints: msg.enabled_joints,
      fault_joints: msg.fault_joints,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      robot_name: msg.robot_name.to_string(),
      system_status: msg.system_status,
      is_emergency_stopped: msg.is_emergency_stopped,
      emergency_reason: msg.emergency_reason.to_string(),
      emergency_stop_count: msg.emergency_stop_count,
      last_fault_limb: msg.last_fault_limb.to_string(),
      last_fault_joint: msg.last_fault_joint.to_string(),
      last_fault_reason: msg.last_fault_reason.to_string(),
      limbs: msg.limbs
          .into_iter()
          .map(super::msg::LimbStatus::from_rmw_message)
          .collect(),
      total_joints: msg.total_joints,
      enabled_joints: msg.enabled_joints,
      fault_joints: msg.fault_joints,
    }
  }
}


