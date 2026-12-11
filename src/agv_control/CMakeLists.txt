cmake_minimum_required(VERSION 3.8)
project(agv_control)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(agv_interfaces REQUIRED)
find_package(action_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(nav2_msgs REQUIRED)
find_package(PahoMqttCpp REQUIRED)
find_package(nlohmann_json REQUIRED)
#for simulating dynamics in gazebo
find_package(gz_transport_vendor REQUIRED)
find_package(gz_msgs_vendor REQUIRED)
find_package(gz-transport13 REQUIRED)
find_package(gz-msgs10 REQUIRED)
find_package(Threads REQUIRED)
#for simulating dynamics in gazebo

add_executable(AGV_StampedVelocityConverter src/AGV_StampedVelocityConverter.cpp)
ament_target_dependencies(AGV_StampedVelocityConverter rclcpp geometry_msgs)
add_executable(AGV_FaultInjector src/AGV_FaultInjector.cpp)
ament_target_dependencies(AGV_FaultInjector rclcpp sensor_msgs agv_interfaces)
add_executable(AGV_SafetySupervision src/AGV_SafetySupervision.cpp)
ament_target_dependencies(AGV_SafetySupervision rclcpp agv_interfaces sensor_msgs geometry_msgs action_msgs)
add_executable(AGV_FleetMonitoringDashboard src/AGV_FleetMonitoringDashboard.cpp)
ament_target_dependencies(AGV_FleetMonitoringDashboard rclcpp agv_interfaces sensor_msgs geometry_msgs action_msgs nav_msgs nav2_msgs PahoMqttCpp nlohmann_json)
add_executable(AGV_GazeboTrafficMotion src/AGV_GazeboTrafficMotion.cpp)

target_link_libraries(AGV_FleetMonitoringDashboard
    PahoMqttCpp::paho-mqttpp3
    nlohmann_json::nlohmann_json
)

#for simulating dynamics in gazebo
target_compile_features(AGV_GazeboTrafficMotion PRIVATE cxx_std_17)

target_link_libraries(AGV_GazeboTrafficMotion
  gz-transport13::core
  gz-msgs10::core
  Threads::Threads
)
#for simulating dynamics in gazebo

install(TARGETS
  AGV_StampedVelocityConverter
  AGV_FaultInjector
  AGV_SafetySupervision
  AGV_FleetMonitoringDashboard
  AGV_GazeboTrafficMotion
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()