# generated from rosidl_generator_py/resource/_idl.py.em
# with input from humanoid_msgs:msg/HardwareStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_HardwareStatus(type):
    """Metaclass of message 'HardwareStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'SYSTEM_UNINITIALIZED': 0,
        'SYSTEM_OK': 1,
        'SYSTEM_DEGRADED': 2,
        'SYSTEM_EMERGENCY_STOP': 3,
        'SYSTEM_FAULT': 4,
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
                'humanoid_msgs.msg.HardwareStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__hardware_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__hardware_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__hardware_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__hardware_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__hardware_status

            from humanoid_msgs.msg import LimbStatus
            if LimbStatus.__class__._TYPE_SUPPORT is None:
                LimbStatus.__class__.__import_type_support__()

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'SYSTEM_UNINITIALIZED': cls.__constants['SYSTEM_UNINITIALIZED'],
            'SYSTEM_OK': cls.__constants['SYSTEM_OK'],
            'SYSTEM_DEGRADED': cls.__constants['SYSTEM_DEGRADED'],
            'SYSTEM_EMERGENCY_STOP': cls.__constants['SYSTEM_EMERGENCY_STOP'],
            'SYSTEM_FAULT': cls.__constants['SYSTEM_FAULT'],
        }

    @property
    def SYSTEM_UNINITIALIZED(self):
        """Message constant 'SYSTEM_UNINITIALIZED'."""
        return Metaclass_HardwareStatus.__constants['SYSTEM_UNINITIALIZED']

    @property
    def SYSTEM_OK(self):
        """Message constant 'SYSTEM_OK'."""
        return Metaclass_HardwareStatus.__constants['SYSTEM_OK']

    @property
    def SYSTEM_DEGRADED(self):
        """Message constant 'SYSTEM_DEGRADED'."""
        return Metaclass_HardwareStatus.__constants['SYSTEM_DEGRADED']

    @property
    def SYSTEM_EMERGENCY_STOP(self):
        """Message constant 'SYSTEM_EMERGENCY_STOP'."""
        return Metaclass_HardwareStatus.__constants['SYSTEM_EMERGENCY_STOP']

    @property
    def SYSTEM_FAULT(self):
        """Message constant 'SYSTEM_FAULT'."""
        return Metaclass_HardwareStatus.__constants['SYSTEM_FAULT']


class HardwareStatus(metaclass=Metaclass_HardwareStatus):
    """
    Message class 'HardwareStatus'.

    Constants:
      SYSTEM_UNINITIALIZED
      SYSTEM_OK
      SYSTEM_DEGRADED
      SYSTEM_EMERGENCY_STOP
      SYSTEM_FAULT
    """

    __slots__ = [
        '_header',
        '_robot_name',
        '_system_status',
        '_is_emergency_stopped',
        '_emergency_reason',
        '_emergency_stop_count',
        '_last_fault_limb',
        '_last_fault_joint',
        '_last_fault_reason',
        '_limbs',
        '_total_joints',
        '_enabled_joints',
        '_fault_joints',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'robot_name': 'string',
        'system_status': 'uint8',
        'is_emergency_stopped': 'boolean',
        'emergency_reason': 'string',
        'emergency_stop_count': 'uint64',
        'last_fault_limb': 'string',
        'last_fault_joint': 'string',
        'last_fault_reason': 'string',
        'limbs': 'sequence<humanoid_msgs/LimbStatus>',
        'total_joints': 'uint32',
        'enabled_joints': 'uint32',
        'fault_joints': 'uint32',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('uint64'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['humanoid_msgs', 'msg'], 'LimbStatus')),  # noqa: E501
        rosidl_parser.definition.BasicType('uint32'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint32'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint32'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.robot_name = kwargs.get('robot_name', str())
        self.system_status = kwargs.get('system_status', int())
        self.is_emergency_stopped = kwargs.get('is_emergency_stopped', bool())
        self.emergency_reason = kwargs.get('emergency_reason', str())
        self.emergency_stop_count = kwargs.get('emergency_stop_count', int())
        self.last_fault_limb = kwargs.get('last_fault_limb', str())
        self.last_fault_joint = kwargs.get('last_fault_joint', str())
        self.last_fault_reason = kwargs.get('last_fault_reason', str())
        self.limbs = kwargs.get('limbs', [])
        self.total_joints = kwargs.get('total_joints', int())
        self.enabled_joints = kwargs.get('enabled_joints', int())
        self.fault_joints = kwargs.get('fault_joints', int())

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
        if self.header != other.header:
            return False
        if self.robot_name != other.robot_name:
            return False
        if self.system_status != other.system_status:
            return False
        if self.is_emergency_stopped != other.is_emergency_stopped:
            return False
        if self.emergency_reason != other.emergency_reason:
            return False
        if self.emergency_stop_count != other.emergency_stop_count:
            return False
        if self.last_fault_limb != other.last_fault_limb:
            return False
        if self.last_fault_joint != other.last_fault_joint:
            return False
        if self.last_fault_reason != other.last_fault_reason:
            return False
        if self.limbs != other.limbs:
            return False
        if self.total_joints != other.total_joints:
            return False
        if self.enabled_joints != other.enabled_joints:
            return False
        if self.fault_joints != other.fault_joints:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

    @builtins.property
    def robot_name(self):
        """Message field 'robot_name'."""
        return self._robot_name

    @robot_name.setter
    def robot_name(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'robot_name' field must be of type 'str'"
        self._robot_name = value

    @builtins.property
    def system_status(self):
        """Message field 'system_status'."""
        return self._system_status

    @system_status.setter
    def system_status(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'system_status' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'system_status' field must be an unsigned integer in [0, 255]"
        self._system_status = value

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
    def emergency_reason(self):
        """Message field 'emergency_reason'."""
        return self._emergency_reason

    @emergency_reason.setter
    def emergency_reason(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'emergency_reason' field must be of type 'str'"
        self._emergency_reason = value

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
    def last_fault_limb(self):
        """Message field 'last_fault_limb'."""
        return self._last_fault_limb

    @last_fault_limb.setter
    def last_fault_limb(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'last_fault_limb' field must be of type 'str'"
        self._last_fault_limb = value

    @builtins.property
    def last_fault_joint(self):
        """Message field 'last_fault_joint'."""
        return self._last_fault_joint

    @last_fault_joint.setter
    def last_fault_joint(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'last_fault_joint' field must be of type 'str'"
        self._last_fault_joint = value

    @builtins.property
    def last_fault_reason(self):
        """Message field 'last_fault_reason'."""
        return self._last_fault_reason

    @last_fault_reason.setter
    def last_fault_reason(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'last_fault_reason' field must be of type 'str'"
        self._last_fault_reason = value

    @builtins.property
    def limbs(self):
        """Message field 'limbs'."""
        return self._limbs

    @limbs.setter
    def limbs(self, value):
        if __debug__:
            from humanoid_msgs.msg import LimbStatus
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
                 all(isinstance(v, LimbStatus) for v in value) and
                 True), \
                "The 'limbs' field must be a set or sequence and each value of type 'LimbStatus'"
        self._limbs = value

    @builtins.property
    def total_joints(self):
        """Message field 'total_joints'."""
        return self._total_joints

    @total_joints.setter
    def total_joints(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'total_joints' field must be of type 'int'"
            assert value >= 0 and value < 4294967296, \
                "The 'total_joints' field must be an unsigned integer in [0, 4294967295]"
        self._total_joints = value

    @builtins.property
    def enabled_joints(self):
        """Message field 'enabled_joints'."""
        return self._enabled_joints

    @enabled_joints.setter
    def enabled_joints(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enabled_joints' field must be of type 'int'"
            assert value >= 0 and value < 4294967296, \
                "The 'enabled_joints' field must be an unsigned integer in [0, 4294967295]"
        self._enabled_joints = value

    @builtins.property
    def fault_joints(self):
        """Message field 'fault_joints'."""
        return self._fault_joints

    @fault_joints.setter
    def fault_joints(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'fault_joints' field must be of type 'int'"
            assert value >= 0 and value < 4294967296, \
                "The 'fault_joints' field must be an unsigned integer in [0, 4294967295]"
        self._fault_joints = value
