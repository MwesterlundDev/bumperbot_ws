#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <chrono>

using namespace std::chrono_literals;


class SimplePublisher : public rclcpp::Node
{
public:
  SimplePublisher() : Node("simple_publisher"), counter_(0)
  {
    pub_ = create_publisher<std_msgs::msg::String>("chatter", 10);
    timer_ = create_wall_timer(1s, std::bind(&SimplePublisher::timerCallback, this));

    RCLCPP_INFO(get_logger(), "publishing at 1Hz");
  }

private:
  unsigned int counter_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;

  void timerCallback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello Ros2 - counter: " + std::to_string(counter_);
    counter_++;

    pub_->publish(message);
  }
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv); // inits the rclcpp
  auto node = std::make_shared<SimplePublisher>(); // creates node of type SimplePublisher
  rclcpp::spin(node); // starts it
  rclcpp::shutdown();

  return 0;
}
