# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "drl_navigator: 0 messages, 1 services")

set(MSG_I_FLAGS "-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(drl_navigator_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv" NAME_WE)
add_custom_target(_drl_navigator_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "drl_navigator" "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv" ""
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages

### Generating Services
_generate_srv_cpp(drl_navigator
  "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/drl_navigator
)

### Generating Module File
_generate_module_cpp(drl_navigator
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/drl_navigator
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(drl_navigator_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(drl_navigator_generate_messages drl_navigator_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv" NAME_WE)
add_dependencies(drl_navigator_generate_messages_cpp _drl_navigator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(drl_navigator_gencpp)
add_dependencies(drl_navigator_gencpp drl_navigator_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS drl_navigator_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages

### Generating Services
_generate_srv_eus(drl_navigator
  "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/drl_navigator
)

### Generating Module File
_generate_module_eus(drl_navigator
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/drl_navigator
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(drl_navigator_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(drl_navigator_generate_messages drl_navigator_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv" NAME_WE)
add_dependencies(drl_navigator_generate_messages_eus _drl_navigator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(drl_navigator_geneus)
add_dependencies(drl_navigator_geneus drl_navigator_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS drl_navigator_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages

### Generating Services
_generate_srv_lisp(drl_navigator
  "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/drl_navigator
)

### Generating Module File
_generate_module_lisp(drl_navigator
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/drl_navigator
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(drl_navigator_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(drl_navigator_generate_messages drl_navigator_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv" NAME_WE)
add_dependencies(drl_navigator_generate_messages_lisp _drl_navigator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(drl_navigator_genlisp)
add_dependencies(drl_navigator_genlisp drl_navigator_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS drl_navigator_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages

### Generating Services
_generate_srv_nodejs(drl_navigator
  "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/drl_navigator
)

### Generating Module File
_generate_module_nodejs(drl_navigator
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/drl_navigator
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(drl_navigator_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(drl_navigator_generate_messages drl_navigator_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv" NAME_WE)
add_dependencies(drl_navigator_generate_messages_nodejs _drl_navigator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(drl_navigator_gennodejs)
add_dependencies(drl_navigator_gennodejs drl_navigator_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS drl_navigator_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages

### Generating Services
_generate_srv_py(drl_navigator
  "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/drl_navigator
)

### Generating Module File
_generate_module_py(drl_navigator
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/drl_navigator
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(drl_navigator_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(drl_navigator_generate_messages drl_navigator_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv" NAME_WE)
add_dependencies(drl_navigator_generate_messages_py _drl_navigator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(drl_navigator_genpy)
add_dependencies(drl_navigator_genpy drl_navigator_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS drl_navigator_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/drl_navigator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/drl_navigator
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(drl_navigator_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/drl_navigator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/drl_navigator
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(drl_navigator_generate_messages_eus std_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/drl_navigator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/drl_navigator
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(drl_navigator_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/drl_navigator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/drl_navigator
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(drl_navigator_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/drl_navigator)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/drl_navigator\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/drl_navigator
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(drl_navigator_generate_messages_py std_msgs_generate_messages_py)
endif()
