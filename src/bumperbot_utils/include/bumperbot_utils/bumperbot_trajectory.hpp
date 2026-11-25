#ifndef BUMPERBOT_TRAJECTORY_HPP
#define BUMPERBOT_TRAJECTORY_HPP

#include<rclcpp/rclcpp.hpp>
#include<nav_msgs/msg/path.hpp>
#include<nav_msgs/msg/odometry.hpp>

class BumperbotTrajectory : public rclcpp::Node
{
public:
  BumperbotTrajectory(const std::string &name);

private:
  void odomCallback(const nav_msgs::msg::Odometry &msg);

  rclcpp::Publisher<nav_msgs::msg::Path>::SharedPtr trajectory_pub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  nav_msgs::msg::Path current_path_;
};

#endif
