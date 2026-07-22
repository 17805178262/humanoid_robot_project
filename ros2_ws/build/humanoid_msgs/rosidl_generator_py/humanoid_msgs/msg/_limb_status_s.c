// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from humanoid_msgs:msg/LimbStatus.idl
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
#include "humanoid_msgs/msg/detail/limb_status__struct.h"
#include "humanoid_msgs/msg/detail/limb_status__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

#include "rosidl_runtime_c/primitives_sequence.h"
#include "rosidl_runtime_c/primitives_sequence_functions.h"

// Nested array functions includes
#include "humanoid_msgs/msg/detail/motor_status__functions.h"
// end nested array functions include
bool humanoid_msgs__msg__motor_status__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * humanoid_msgs__msg__motor_status__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool humanoid_msgs__msg__limb_status__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[42];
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
    assert(strncmp("humanoid_msgs.msg._limb_status.LimbStatus", full_classname_dest, 41) == 0);
  }
  humanoid_msgs__msg__LimbStatus * ros_message = _ros_message;
  {  // limb_name
    PyObject * field = PyObject_GetAttrString(_pymsg, "limb_name");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->limb_name, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // limb_status
    PyObject * field = PyObject_GetAttrString(_pymsg, "limb_status");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->limb_status = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // is_enabled
    PyObject * field = PyObject_GetAttrString(_pymsg, "is_enabled");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->is_enabled = (Py_True == field);
    Py_DECREF(field);
  }
  {  // has_fault
    PyObject * field = PyObject_GetAttrString(_pymsg, "has_fault");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->has_fault = (Py_True == field);
    Py_DECREF(field);
  }
  {  // has_communication_timeout
    PyObject * field = PyObject_GetAttrString(_pymsg, "has_communication_timeout");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->has_communication_timeout = (Py_True == field);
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
  {  // emergency_stop_count
    PyObject * field = PyObject_GetAttrString(_pymsg, "emergency_stop_count");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->emergency_stop_count = PyLong_AsUnsignedLongLong(field);
    Py_DECREF(field);
  }
  {  // motors
    PyObject * field = PyObject_GetAttrString(_pymsg, "motors");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'motors'");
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
    if (!humanoid_msgs__msg__MotorStatus__Sequence__init(&(ros_message->motors), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create humanoid_msgs__msg__MotorStatus__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    humanoid_msgs__msg__MotorStatus * dest = ros_message->motors.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!humanoid_msgs__msg__motor_status__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }
  {  // last_failed_joint
    PyObject * field = PyObject_GetAttrString(_pymsg, "last_failed_joint");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->last_failed_joint, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // last_failure_reason
    PyObject * field = PyObject_GetAttrString(_pymsg, "last_failure_reason");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->last_failure_reason, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * humanoid_msgs__msg__limb_status__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of LimbStatus */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("humanoid_msgs.msg._limb_status");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "LimbStatus");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  humanoid_msgs__msg__LimbStatus * ros_message = (humanoid_msgs__msg__LimbStatus *)raw_ros_message;
  {  // limb_name
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->limb_name.data,
      strlen(ros_message->limb_name.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "limb_name", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // limb_status
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->limb_status);
    {
      int rc = PyObject_SetAttrString(_pymessage, "limb_status", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // is_enabled
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->is_enabled ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "is_enabled", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // has_fault
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->has_fault ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "has_fault", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // has_communication_timeout
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->has_communication_timeout ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "has_communication_timeout", field);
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
  {  // motors
    PyObject * field = NULL;
    size_t size = ros_message->motors.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    humanoid_msgs__msg__MotorStatus * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->motors.data[i]);
      PyObject * pyitem = humanoid_msgs__msg__motor_status__convert_to_py(item);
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
      int rc = PyObject_SetAttrString(_pymessage, "motors", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // last_failed_joint
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->last_failed_joint.data,
      strlen(ros_message->last_failed_joint.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "last_failed_joint", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // last_failure_reason
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->last_failure_reason.data,
      strlen(ros_message->last_failure_reason.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "last_failure_reason", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
