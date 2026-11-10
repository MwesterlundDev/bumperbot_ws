from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable
from launch.substitutions import Command, LaunchConfiguration

from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue

import os
from ament_index_python import get_package_share_directory


def generate_launch_description():
    bumperbot_description_dir = get_package_share_directory("bumperbot_description")

    model_arg = DeclareLaunchArgument(
            name="model",
            default_value=os.path.join(
                get_package_share_directory("bumperbot_description"), "urdf", "bumperbot.urdf.xacro"
            ),
            description="Absolute Path to robot URDF file"
        )

    robot_description = ParameterValue(Command(["xacro ", LaunchConfiguration("model")]), value_type=str)

    robot_state_publisher = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{
            "robot_description": robot_description
        }]
    )

    gazebo_resource_path = SetEnvironmentVariable([
        name="GAZEBO_SIM_RESOURCE_PATH",
        value=[bumperbot_description_dir]
    ])

    return LaunchDescription([

    ])
