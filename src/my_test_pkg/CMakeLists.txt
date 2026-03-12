cmake_minimum_required(VERSION 3.10)
project(my_test_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(octomap_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(my_test_node src/my_test_node.cpp)
ament_target_dependencies(my_test_node rclcpp std_msgs octomap_msgs)

install(
  TARGETS my_test_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
