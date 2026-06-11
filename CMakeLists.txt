cmake_minimum_required(VERSION 3.8)
project(ros2_kinect360)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(rclcpp REQUIRED)
# find_package(Threads REQUIRED)

find_package(libfreenect REQUIRED)
find_package(OpenCV REQUIRED)

find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)

find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(depth_image_proc REQUIRED)
find_package(camera_info_manager REQUIRED)

add_library(ros2_kinect360_component SHARED src/kinect_component.cpp)
target_compile_definitions(ros2_kinect360_component
  PRIVATE "COMPOSITION_BUILDING_DLL")
ament_target_dependencies(ros2_kinect360_component
  rclcpp
  sensor_msgs
  std_msgs
  cv_bridge
  camera_info_manager
  rclcpp_components
  ament_index_cpp
  image_transport
  OpenCV)
target_link_libraries(ros2_kinect360_component
  freenect)
rclcpp_components_register_nodes(ros2_kinect360_component "ros2_kinect360::KinectComponent")

add_executable(ros2_kinect360_node
  src/ros2_kinect360_node.cpp)
target_link_libraries(ros2_kinect360_node
  ros2_kinect360_component)
ament_target_dependencies(ros2_kinect360_node
  "rclcpp")

install(TARGETS
  ros2_kinect360_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin)

install(TARGETS
  ros2_kinect360_node
  DESTINATION lib/${PROJECT_NAME})

install(
  DIRECTORY cfg launch rviz
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
