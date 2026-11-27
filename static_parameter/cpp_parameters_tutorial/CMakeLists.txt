cmake_minimum_required(VERSION 3.8)
project(cpp_parameters_tutorial)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

add_executable(basic_parameter_node src/basic_parameter_node.cpp)
ament_target_dependencies(basic_parameter_node rclcpp)

install(TARGETS
  basic_parameter_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
