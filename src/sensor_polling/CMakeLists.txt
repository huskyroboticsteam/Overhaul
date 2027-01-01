cmake_minimum_required(VERSION 3.8)
project(sensor_polling)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(ament_cmake_python REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(pcl_conversions REQUIRED)
find_package(PCL REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(Threads REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)

if (BUILD_FOR_ROVER)
  find_package(OpenCV 4.8	EXACT REQUIRED)
else()
  find_package(OpenCV REQUIRED)
endif()

set(UNITREE_SDK_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lidar)
file(GLOB UNITREE_SDK_LIB "${UNITREE_SDK_DIR}/lib/${CMAKE_SYSTEM_PROCESSOR}/*.a")
if(NOT UNITREE_SDK_LIB)
  message(FATAL_ERROR
    "No Unitree SDK library found in ${UNITREE_SDK_DIR}/lib/${CMAKE_SYSTEM_PROCESSOR}")
endif()

add_executable(unitree_lidar
  lidar/publisher.cpp
)

add_executable(basic_cam
  cameras/basic_cam/publisher.cpp
)

target_include_directories(unitree_lidar PRIVATE
  ${UNITREE_SDK_DIR}/include
  ${PCL_INCLUDE_DIRS}
  ${EIGEN3_INCLUDE_DIR}
)

target_compile_definitions(unitree_lidar PRIVATE ${PCL_DEFINITIONS})
target_compile_definitions(unitree_lidar PRIVATE PCL_NO_PRECOMPILE)

ament_target_dependencies(unitree_lidar
  rclcpp geometry_msgs sensor_msgs std_msgs tf2 tf2_ros pcl_conversions)

target_link_libraries(unitree_lidar
  ${UNITREE_SDK_LIB}
  ${PCL_LIBRARIES}
  Threads::Threads)

ament_target_dependencies(basic_cam rclcpp sensor_msgs cv_bridge image_transport OpenCV Threads)

install(TARGETS unitree_lidar
  DESTINATION lib/${PROJECT_NAME}
)

# install rviz file and launch file
install(FILES lidar/rviz/view.rviz
  DESTINATION share/${PROJECT_NAME}/rviz
)

install(FILES lidar/launch/launch.py
  DESTINATION share/${PROJECT_NAME}/launch
)
install(TARGETS basic_cam
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

# Python package + script
ament_python_install_package(${PROJECT_NAME})

install(PROGRAMS
  sensor_polling/pixhawk/publisher.py
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
