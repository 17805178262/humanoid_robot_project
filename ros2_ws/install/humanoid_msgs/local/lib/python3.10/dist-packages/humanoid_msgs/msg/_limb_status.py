# generated from rosidl_generator_py/resource/_idl.py.em
# with input from humanoid_msgs:msg/LimbStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_LimbStatus(type):
    """Metaclass of message 'LimbStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'LIMB_UNINITIALIZED': 0,
        'LIMB_OK': 1,
        'LIMB_FAULT': 2,
        'LIMB_EMERGENCY_STOP': 3,
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('humanoid_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'humanoid_msgs.msg.LimbStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__limb_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__limb_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__limb_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__limb_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__limb_status

            from humanoid_msgs.msg import MotorStatus
            if MotorStatus.__class__._TYPE_SUPPORT is None:
                MotorStatus.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'LIMB_UNINITIALIZED': cls.__constants['LIMB_UNINITIALIZED'],
            'LIMB_OK': cls.__constants['LIMB_OK'],
            'LIMB_FAULT': cls.__constants['LIMB_FAULT'],
            'LIMB_EMERGENCY_STOP': cls.__constants['LIMB_EMERGENCY_STOP'],
        }

    @property
    def LIMB_UNINITIALIZED(self):
        """Message constant 'LIMB_UNINITIALIZED'."""
        return Metaclass_LimbStatus.__constants['LIMB_UNINITIALIZED']

    @property
    def LIMB_OK(self):
        """Message constant 'LIMB_OK'."""
        return Metaclass_LimbStatus.__constants['LIMB_OK']

    @property
    def LIMB_FAULT(self):
        """Message constant 'LIMB_FAULT'."""
        return Metaclass_LimbStatus.__constants['LIMB_FAULT']

    @property
    def LIMB_EMERGENCY_STOP(self):
        """Message constant 'LIMB_EMERGENCY_STOP'."""
        return Metaclass_LimbStatus.__constants['LIMB_EMERGENCY_STOP']


class LimbStatus(metaclass=Metaclass_LimbStatus):
    """
    Message class 'LimbStatus'.

    Constants:
      LIMB_UNINITIALIZED
      LIMB_OK
      LIMB_FAULT
      LIMB_EMERGENCY_STOP
    """

    __slots__ = [
        '_limb_name',
        '_limb_status',
        '_is_enabled',
        '_has_fault',
        '_has_communication_timeout',
        '_is_emergency_stopped',
        '_emergency_stop_count',
        '_motors',
        '_last_failed_joint',
        '_last_failure_reason',
    ]

    _fields_and_field_types = {
        'limb_name': 'string',
        'limb_status': 'uint8',
        'is_enabled': 'boolean',
        'has_fault': 'boolean',
        'has_communication_timeout': 'boolean',
        'is_emergency_stopped': 'boolean',
        'emergency_stop_count': 'uint64',
        'motors': 'sequence<humanoid_msgs/MotorStatus>',
        'last_failed_joint': 'string',
        'last_failure_reason': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint64'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['humanoid_msgs', 'msg'], 'MotorStatus')),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.limb_name = kwargs.get('limb_name', str())
        self.limb_status = kwargs.get('limb_status', int())
        self.is_enabled = kwargs.get('is_enabled', bool())
        self.has_fault = kwargs.get('has_fault', bool())
        self.has_communication_timeout = kwargs.get('has_communication_timeout', bool())
        self.is_emergency_stopped = kwargs.get('is_emergency_stopped', bool())
        self.emergency_stop_count = kwargs.get('emergency_stop_count', int())
        self.motors = kwargs.get('motors', [])
        self.last_failed_joint = kwargs.get('last_failed_joint', str())
        self.last_failure_reason = kwargs.get('last_failure_reason', str())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.limb_name != other.limb_name:
            return False
        if self.limb_status != other.limb_status:
            return False
        if self.is_enabled != other.is_enabled:
            return False
        if self.has_fault != other.has_fault:
            return False
        if self.has_communication_timeout != other.has_communication_timeout:
            return False
        if self.is_emergency_stopped != other.is_emergency_stopped:
            return False
        if self.emergency_stop_count != other.emergency_stop_count:
            return False
        if self.motors != other.motors:
            return False
        if self.last_failed_joint != other.last_failed_joint:
            return False
        if self.last_failure_reason != other.last_failure_reason:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def limb_name(self):
        """Message field 'limb_name'."""
        return self._limb_name

    @limb_name.setter
    def limb_name(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'limb_name' field must be of type 'str'"
        self._limb_name = value

    @builtins.property
    def limb_status(self):
        """Message field 'limb_status'."""
        return self._limb_status

    @limb_status.setter
    def limb_status(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'limb_status' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'limb_status' field must be an unsigned integer in [0, 255]"
        self._limb_status = value

    @builtins.property
    def is_enabled(self):
        """Message field 'is_enabled'."""
        return self._is_enabled

    @is_enabled.setter
    def is_enabled(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'is_enabled' field must be of type 'bool'"
        self._is_enabled = value

    @builtins.property
    def has_fault(self):
        """Message field 'has_fault'."""
        return self._has_fault

    @has_fault.setter
    def has_fault(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'has_fault' field must be of type 'bool'"
        self._has_fault = value

    @builtins.property
    def has_communication_timeout(self):
        """Message field 'has_communication_timeout'."""
        return self._has_communication_timeout

    @has_communication_timeout.setter
    def has_communication_timeout(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'has_communication_timeout' field must be of type 'bool'"
        self._has_communication_timeout = value

    @builtins.property
    def is_emergency_stopped(self):
        """Message field 'is_emergency_stopped'."""
        return self._is_emergency_stopped

    @is_emergency_stopped.setter
    def is_emergency_stopped(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'is_emergency_stopped' field must be of type 'bool'"
        self._is_emergency_stopped = value

    @builtins.property
    def emergency_stop_count(self):
        """Message field 'emergency_stop_count'."""
        return self._emergency_stop_count

    @emergency_stop_count.setter
    def emergency_stop_count(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'emergency_stop_count' field must be of type 'int'"
            assert value >= 0 and value < 18446744073709551616, \
                "The 'emergency_stop_count' field must be an unsigned integer in [0, 18446744073709551615]"
        self._emergency_stop_count = value

    @builtins.property
    def motors(self):
        """Message field 'motors'."""
        return self._motors

    @motors.setter
    def motors(self, value):
        if __debug__:
            from humanoid_msgs.msg import MotorStatus
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, MotorStatus) for v in value) and
                 True), \
                "The 'motors' field must be a set or sequence and each value of type 'MotorStatus'"
        self._motors = value

    @builtins.property
    def last_failed_joint(self):
        """Message field 'last_failed_joint'."""
        return self._last_failed_joint

    @last_failed_joint.setter
    def last_failed_joint(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'last_failed_joint' field must be of type 'str'"
        self._last_failed_joint = value

    @builtins.property
    def last_failure_reason(self):
        """Message field 'last_failure_reason'."""
        return self._last_failure_reason

    @last_failure_reason.setter
    def last_failure_reason(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'last_failure_reason' field must be of type 'str'"
        self._last_failure_reason = value
