# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_humanoid_perception_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED humanoid_perception_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(humanoid_perception_FOUND FALSE)
  elseif(NOT humanoid_perception_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(humanoid_perception_FOUND FALSE)
  endif()
  return()
endif()
set(_humanoid_perception_CONFIG_INCLUDED TRUE)

# output package information
if(NOT humanoid_perception_FIND_QUIETLY)
  message(STATUS "Found humanoid_perception: 0.0.0 (${humanoid_perception_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'humanoid_perception' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${humanoid_perception_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(humanoid_perception_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${humanoid_perception_DIR}/${_extra}")
endforeach()
