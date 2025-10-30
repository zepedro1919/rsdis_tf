cmake_minimum_required(VERSION 3.0.2)
project(rsdis_tf)

find_package(catkin REQUIRED COMPONENTS
  std_msgs
  geometry_msgs
  sensor_msgs
  cv_bridge
  image_transport
  roscpp
)

catkin_package()

include_directories(
  ${catkin_INCLUDE_DIRS}
)

add_executable(motor_control_node src/motor_control.cpp)
target_link_libraries(motor_control_node
  ${catkin_LIBRARIES}
  wiringPi
)
add_dependencies(motor_control_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

catkin_install_python(PROGRAMS
  src/teleop.py
  src/image_processing.py
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

# Install launch files so roslaunch finds them when the package is installed
install(DIRECTORY launch
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)
