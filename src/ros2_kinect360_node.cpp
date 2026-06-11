#include "rclcpp/rclcpp.hpp"
#include "ros2_kinect360/kinect_component.hpp"

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::NodeOptions options;
  auto node = std::make_shared<ros2_kinect360::KinectComponent>(options);
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
