# generated from rosidl_generator_py/resource/_idl.py.em
# with input from humanoid_msgs:msg/MotorStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_MotorStatus(type):
    """Metaclass of message 'MotorStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'DRIVER_UNINITIALIZED': 0,
        'DRIVER_OFFLINE': 1,
        'DRIVER_ONLINE': 2,
        'DRIVER_FAULT': 3,
        'DRIVER_ENABLED': 4,
        'DRIVER_RUNNING': 5,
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
                'humanoid_msgs.msg.MotorStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__motor_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__motor_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__motor_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__motor_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__motor_status

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'DRIVER_UNINITIALIZED': cls.__constants['DRIVER_UNINITIALIZED'],
            'DRIVER_OFFLINE': cls.__constants['DRIVER_OFFLINE'],
            'DRIVER_ONLINE': cls.__constants['DRIVER_ONLINE'],
            'DRIVER_FAULT': cls.__constants['DRIVER_FAULT'],
            'DRIVER_ENABLED': cls.__constants['DRIVER_ENABLED'],
            'DRIVER_RUNNING': cls.__constants['DRIVER_RUNNING'],
        }

    @property
    def DRIVER_UNINITIALIZED(self):
        """Message constant 'DRIVER_UNINITIALIZED'."""
        return Metaclass_MotorStatus.__constants['DRIVER_UNINITIALIZED']

    @property
    def DRIVER_OFFLINE(self):
        """Message constant 'DRIVER_OFFLINE'."""
        return Metaclass_MotorStatus.__constants['DRIVER_OFFLINE']

    @property
    def DRIVER_ONLINE(self):
        """Message constant 'DRIVER_ONLINE'."""
        return Metaclass_MotorStatus.__constants['DRIVER_ONLINE']

    @property
    def DRIVER_FAULT(self):
        """Message constant 'DRIVER_FAULT'."""
        return Metaclass_MotorStatus.__constants['DRIVER_FAULT']

    @property
    def DRIVER_ENABLED(self):
        """Message constant 'DRIVER_ENABLED'."""
        return Metaclass_MotorStatus.__constants['DRIVER_ENABLED']

    @property
    def DRIVER_RUNNING(self):
        """Message constant 'DRIVER_RUNNING'."""
        return Metaclass_MotorStatus.__constants['DRIVER_RUNNING']


class MotorStatus(metaclass=Metaclass_MotorStatus):
    """
    Message class 'MotorStatus'.

    Constants:
      DRIVER_UNINITIALIZED
      DRIVER_OFFLINE
      DRIVER_ONLINE
      DRIVER_FAULT
      DRIVER_ENABLED
      DRIVER_RUNNING
    """

    __slots__ = [
        '_joint_name',
        '_node_id',
        '_driver_status',
        '_position',
        '_velocity',
        '_effort',
        '_error_code',
        '_error_message',
        '_tpdo_received',
        '_send_success_count',
        '_send_fail_count',
        '_last_send_ok',
        '_last_send_error_message',
    ]

    _fields_and_field_types = {
        'joint_name': 'string',
        'node_id': 'uint8',
        'driver_status': 'uint8',
        'position': 'double',
        'velocity': 'double',
        'effort': 'double',
        'error_code': 'uint16',
        'error_message': 'string',
        'tpdo_received': 'boolean',
        'send_success_count': 'uint64',
        'send_fail_count': 'uint64',
        'last_send_ok': 'boolean',
        'last_send_error_message': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint64'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint64'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.joint_name = kwargs.get('joint_name', str())
        self.node_id = kwargs.get('node_id', int())
        self.driver_status = kwargs.get('driver_status', int())
        self.position = kwargs.get('position', float())
        self.velocity = kwargs.get('velocity', float())
        self.effort = kwargs.get('effort', float())
        self.error_code = kwargs.get('error_code', int())
        self.error_message = kwargs.get('error_message', str())
        self.tpdo_received = kwargs.get('tpdo_received', bool())
        self.send_success_count = kwargs.get('send_success_count', int())
        self.send_fail_count = kwargs.get('send_fail_count', int())
        self.last_send_ok = kwargs.get('last_send_ok', bool())
        self.last_send_error_message = kwargs.get('last_send_error_message', str())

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
        if self.joint_name != other.joint_name:
            return False
        if self.node_id != other.node_id:
            return False
        if self.driver_status != other.driver_status:
            return False
        if self.position != other.position:
            return False
        if self.velocity != other.velocity:
            return False
        if self.effort != other.effort:
            return False
        if self.error_code != other.error_code:
            return False
        if self.error_message != other.error_message:
            return False
        if self.tpdo_received != other.tpdo_received:
            return False
        if self.send_success_count != other.send_success_count:
            return False
        if self.send_fail_count != other.send_fail_count:
            return False
        if self.last_send_ok != other.last_send_ok:
            return False
        if self.last_send_error_message != other.last_send_error_message:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def joint_name(self):
        """Message field 'joint_name'."""
        return self._joint_name

    @joint_name.setter
    def joint_name(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'joint_name' field must be of type 'str'"
        self._joint_name = value

    @builtins.property
    def node_id(self):
        """Message field 'node_id'."""
        return self._node_id

    @node_id.setter
    def node_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'node_id' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'node_id' field must be an unsigned integer in [0, 255]"
        self._node_id = value

    @builtins.property
    def driver_status(self):
        """Message field 'driver_status'."""
        return self._driver_status

    @driver_status.setter
    def driver_status(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'driver_status' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'driver_status' field must be an unsigned integer in [0, 255]"
        self._driver_status = value

    @builtins.property
    def position(self):
        """Message field 'position'."""
        return self._position

    @position.setter
    def position(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'position' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'position' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._position = value

    @builtins.property
    def velocity(self):
        """Message field 'velocity'."""
        return self._velocity

    @velocity.setter
    def velocity(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'velocity' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'velocity' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._velocity = value

    @builtins.property
    def effort(self):
        """Message field 'effort'."""
        return self._effort

    @effort.setter
    def effort(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'effort' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'effort' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._effort = value

    @builtins.property
    def error_code(self):
        """Message field 'error_code'."""
        return self._error_code

    @error_code.setter
    def error_code(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'error_code' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'error_code' field must be an unsigned integer in [0, 65535]"
        self._error_code = value

    @builtins.property
    def error_message(self):
        """Message field 'error_message'."""
        return self._error_message

    @error_message.setter
    def error_message(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'error_message' field must be of type 'str'"
        self._error_message = value

    @builtins.property
    def tpdo_received(self):
        """Message field 'tpdo_received'."""
        return self._tpdo_received

    @tpdo_received.setter
    def tpdo_received(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'tpdo_received' field must be of type 'bool'"
        self._tpdo_received = value

    @builtins.property
    def send_success_count(self):
        """Message field 'send_success_count'."""
        return self._send_success_count

    @send_success_count.setter
    def send_success_count(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'send_success_count' field must be of type 'int'"
            assert value >= 0 and value < 18446744073709551616, \
                "The 'send_success_count' field must be an unsigned integer in [0, 18446744073709551615]"
        self._send_success_count = value

    @builtins.property
    def send_fail_count(self):
        """Message field 'send_fail_count'."""
        return self._send_fail_count

    @send_fail_count.setter
    def send_fail_count(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'send_fail_count' field must be of type 'int'"
            assert value >= 0 and value < 18446744073709551616, \
                "The 'send_fail_count' field must be an unsigned integer in [0, 18446744073709551615]"
        self._send_fail_count = value

    @builtins.property
    def last_send_ok(self):
        """Message field 'last_send_ok'."""
        return self._last_send_ok

    @last_send_ok.setter
    def last_send_ok(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'last_send_ok' field must be of type 'bool'"
        self._last_send_ok = value

    @builtins.property
    def last_send_error_message(self):
        """Message field 'last_send_error_message'."""
        return self._last_send_error_message

    @last_send_error_message.setter
    def last_send_error_message(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'last_send_error_message' field must be of type 'str'"
        self._last_send_error_message = value
