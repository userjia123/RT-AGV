cmake_minimum_required(VERSION 2.8.3)
project(task_executor)

# Find catkin and required components for both Python and C++
find_package(catkin REQUIRED COMPONENTS
  roscpp
  rospy
  std_msgs
  geometry_msgs
  move_base_msgs
  actionlib_msgs
  task_msgs
)

# Catkin package definition
catkin_package(
  INCLUDE_DIRS include
  LIBRARIES ${PROJECT_NAME}_cpp
  CATKIN_DEPENDS roscpp rospy std_msgs geometry_msgs move_base_msgs actionlib_msgs task_msgs
)

# Include directories for C++
include_directories(
  include
  ${catkin_INCLUDE_DIRS}
)

# C++ library containing core components
add_library(${PROJECT_NAME}_cpp
  src/TaskExecutor.cpp
  src/TaskManager.cpp
  src/PatrolTask.cpp
  src/TransportTask.cpp
  src/types.cpp
)

# C++ executable
add_executable(task_executor_cpp src/main.cpp)
target_link_libraries(task_executor_cpp
  ${PROJECT_NAME}_cpp
  ${catkin_LIBRARIES}
)

# Install C++ executable
install(TARGETS task_executor_cpp
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

# Install C++ headers
install(DIRECTORY include/${PROJECT_NAME}/
  DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION}
)

# Install Python scripts
catkin_install_python(PROGRAMS
  src/task_executor_node.py
  src/task_manager.py
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

# Install launch files
install(DIRECTORY launch/
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/launch
)

# Install config files
install(DIRECTORY config/
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/config
)