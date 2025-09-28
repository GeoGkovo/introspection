cmake_minimum_required(VERSION 3.8)
project(introspection)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)

add_executable(introspection_node src/introspection_node.cpp)

ament_target_dependencies(introspection_node rclcpp) 


target_include_directories(introspection_node PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(introspection_node PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17

install(TARGETS introspection_node
  DESTINATION lib/${PROJECT_NAME})


ament_package()
