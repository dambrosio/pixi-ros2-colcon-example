#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
// Unused header for dependency purposes
#include "octomap_msgs/msg/octomap.hpp"

using namespace std::chrono_literals;

class MyTestNode : public rclcpp::Node
{
public:
  MyTestNode()
  : Node("my_test_node"), count_(0)
  {
    publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
    timer_ = this->create_wall_timer(
      1s, std::bind(&MyTestNode::timer_callback, this));
    RCLCPP_INFO(this->get_logger(), "my_test_node started");
  }

private:
  void timer_callback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello from my_test_pkg, count: " + std::to_string(count_++);
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
  }

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MyTestNode>());
  rclcpp::shutdown();
  return 0;
}
