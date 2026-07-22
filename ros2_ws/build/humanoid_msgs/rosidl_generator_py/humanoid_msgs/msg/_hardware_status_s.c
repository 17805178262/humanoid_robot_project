// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from humanoid_msgs:msg/HardwareStatus.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "humanoid_msgs/msg/detail/hardware_status__struct.h"
#include "humanoid_msgs/msg/detail/hardware_status__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

#include "rosidl_runtime_c/primitives_sequence.h"
#include "rosidl_runtime_c/primitives_sequence_functions.h"

// Nested array functions includes
#include "humanoid_msgs/msg/detail/limb_status__functions.h"
// end nested array functions include
ROSIDL_GENERATOR_C_IMPORT
bool std_msgs__msg__header__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * std_msgs__msg__header__convert_to_py(void * raw_ros_message);
bool humanoid_msgs__msg__limb_status__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * humanoid_msgs__msg__limb_status__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool humanoid_msgs__msg__hardware_status__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[50];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("humanoid_msgs.msg._hardware_status.HardwareStatus", full_classname_dest, 49) == 0);
  }
  humanoid_msgs__msg__HardwareStatus * ros_message = _ros_message;
  {  // header
    PyObject * field = PyObject_GetAttrString(_pymsg, "header");
    if (!field) {
      return false;
    }
    if (!std_msgs__msg__header__convert_from_py(field, &ros_message->header)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // robot_name
    PyObject * field = PyObject_GetAttrString(_pymsg, "robot_name");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->robot_name, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // system_status
    PyObject * field = PyObject_GetAttrString(_pymsg, "system_status");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->system_status = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // is_emergency_stopped
    PyObject * field = PyObject_GetAttrString(_pymsg, "is_emergency_stopped");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->is_emergency_stopped = (Py_True == field);
    Py_DECREF(field);
  }
  {  // emergency_reason
    PyObject * field = PyObject_GetAttrString(_pymsg, "emergency_reason");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->emergency_reason, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // emergency_stop_count
    PyObject * field = PyObject_GetAttrString(_pymsg, "emergency_stop_count");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->emergency_stop_count = PyLong_AsUnsignedLongLong(field);
    Py_DECREF(field);
  }
  {  // last_fault_limb
    PyObject * field = PyObject_GetAttrString(_pymsg, "last_fault_limb");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->last_fault_limb, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // last_fault_joint
    PyObject * field = PyObject_GetAttrString(_pymsg, "last_fault_joint");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->last_fault_joint, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // last_fault_reason
    PyObject * field = PyObject_GetAttrString(_pymsg, "last_fault_reason");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->last_fault_reason, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // limbs
    PyObject * field = PyObject_GetAttrString(_pymsg, "limbs");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'limbs'");
    if (!seq_field) {
      Py_DECREF(field);
      return false;
    }
    Py_ssize_t size = PySequence_Size(field);
    if (-1 == size) {
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    if (!humanoid_msgs__msg__LimbStatus__Sequence__init(&(ros_message->limbs), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create humanoid_msgs__msg__LimbStatus__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    humanoid_msgs__msg__LimbStatus * dest = ros_message->limbs.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!humanoid_msgs__msg__limb_status__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }
  {  // total_joints
    PyObject * field = PyObject_GetAttrString(_pymsg, "total_joints");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->total_joints = PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enabled_joints
    PyObject * field = PyObject_GetAttrString(_pymsg, "enabled_joints");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enabled_joints = PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // fault_joints
    PyObject * field = PyObject_GetAttrString(_pymsg, "fault_joints");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->fault_joints = PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * humanoid_msgs__msg__hardware_status__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of HardwareStatus */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("humanoid_msgs.msg._hardware_status");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "HardwareStatus");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  humanoid_msgs__msg__HardwareStatus * ros_message = (humanoid_msgs__msg__HardwareStatus *)raw_ros_message;
  {  // header
    PyObject * field = NULL;
    field = std_msgs__msg__header__convert_to_py(&ros_message->header);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "header", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // robot_name
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->robot_name.data,
      strlen(ros_message->robot_name.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "robot_name", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // system_status
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->system_status);
    {
      int rc = PyObject_SetAttrString(_pymessage, "system_status", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // is_emergency_stopped
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->is_emergency_stopped ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "is_emergency_stopped", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // emergency_reason
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->emergency_reason.data,
      strlen(ros_message->emergency_reason.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "emergency_reason", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // emergency_stop_count
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLongLong(ros_message->emergency_stop_count);
    {
      int rc = PyObject_SetAttrString(_pymessage, "emergency_stop_count", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // last_fault_limb
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->last_fault_limb.data,
      strlen(ros_message->last_fault_limb.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "last_fault_limb", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // last_fault_joint
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->last_fault_joint.data,
      strlen(ros_message->last_fault_joint.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "last_fault_joint", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // last_fault_reason
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->last_fault_reason.data,
      strlen(ros_message->last_fault_reason.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "last_fault_reason", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // limbs
    PyObject * field = NULL;
    size_t size = ros_message->limbs.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    humanoid_msgs__msg__LimbStatus * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->limbs.data[i]);
      PyObject * pyitem = humanoid_msgs__msg__limb_status__convert_to_py(item);
      if (!pyitem) {
        Py_DECREF(field);
        return NULL;
      }
      int rc = PyList_SetItem(field, i, pyitem);
      (void)rc;
      assert(rc == 0);
    }
    assert(PySequence_Check(field));
    {
      int rc = PyObject_SetAttrString(_pymessage, "limbs", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // total_joints
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->total_joints);
    {
      int rc = PyObject_SetAttrString(_pymessage, "total_joints", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enabled_joints
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enabled_joints);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enabled_joints", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // fault_joints
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->fault_joints);
    {
      int rc = PyObject_SetAttrString(_pymessage, "fault_joints", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
