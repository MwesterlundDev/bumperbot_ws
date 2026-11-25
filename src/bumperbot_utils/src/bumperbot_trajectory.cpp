#include "bumperbot_utils/bumperbot_trajectory.hpp"
#include <geometry_msgs/msg/pose_stamped.hpp>

using std::placeholders::_1;

BumperbotTrajectory::BumperbotTrajectory(const std::string &name)
  : Node(name)
  {
    declare_parameter("odom_topic", "/bumperbot_controller/odom");
    std::string odom_topic = get_parameter("odom_topic").as_string();

    RCLCPP_INFO_STREAM(get_logger(), "Listening for path on odom topic: " << odom_topic);

    trajectory_pub_ = create_publisher<nav_msgs::msg::Path>("/bumperbot_controller/trajectory", 10);
    odom_sub_ = create_subscription<nav_msgs::msg::Odometry>(odom_topic, 10,
      std::bind(&BumperbotTrajectory::odomCallback, this, _1)
    );
  }

void BumperbotTrajectory::odomCallback(const nav_msgs::msg::Odometry &msg)
{
  current_path_.header.frame_id = msg.header.frame_id;

  geometry_msgs::msg::PoseStamped pose;
  pose.header.frame_id = msg.header.frame_id;
  pose.header.stamp = msg.header.stamp;
  pose.pose.position.x = msg.pose.pose.position.x;
  pose.pose.position.y = msg.pose.pose.position.y;
  pose.pose.position.z = msg.pose.pose.position.z;
  pose.pose.orientation.x = msg.pose.pose.orientation.x;
  pose.pose.orientation.y = msg.pose.pose.orientation.y;
  pose.pose.orientation.z = msg.pose.pose.orientation.z;
  pose.pose.orientation.w = msg.pose.pose.orientation.w;

  current_path_.poses.push_back(pose);
  trajectory_pub_->publish(current_path_);
}

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<BumperbotTrajectory>("bumperbot_trajectory");
  rclcpp::spin(node);
  rclcpp::shutdown();

  return 0;
}
