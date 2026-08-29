// -*-c++-*---------------------------------------------------------------------------------------
// Copyright 2022 Bernd Pfrommer <bernd.pfrommer@gmail.com>
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <iostream>
#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <string>
#include <vector>

#include "ros2topic_hz/ros2topic_hz.hpp"

namespace
{
void print_usage(const char * program_name)
{
  std::cout << "Usage: " << program_name << " --topic <topic_name> [--topic-type <topic_type>] "
            << "[--interval <seconds>]" << std::endl;
}

int exit_with_error(const char * program_name, const std::string & message, int exit_code)
{
  if (!message.empty()) {
    std::cerr << message << std::endl;
  }
  print_usage(program_name);
  rclcpp::shutdown();
  return exit_code;
}
}  // namespace

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  const auto remaining_args = rclcpp::remove_ros_arguments(argc, argv);

  std::string topic;
  std::string topic_type;
  double interval = 1.0;
  for (size_t i = 0; i < remaining_args.size(); ++i) {
    if (remaining_args[i] == "--topic") {
      if (i + 1 >= remaining_args.size()) {
        return exit_with_error(argv[0], "Missing value for --topic", 1);
      }
      topic = remaining_args[++i];
    } else if (remaining_args[i] == "--topic-type") {
      if (i + 1 >= remaining_args.size()) {
        return exit_with_error(argv[0], "Missing value for --topic-type", 1);
      }
      topic_type = remaining_args[++i];
    } else if (remaining_args[i] == "--interval") {
      if (i + 1 >= remaining_args.size()) {
        return exit_with_error(argv[0], "Missing value for --interval", 1);
      }
      try {
        interval = std::stod(remaining_args[++i]);
      } catch (const std::exception &) {
        return exit_with_error(argv[0], "Invalid --interval value: " + remaining_args[i], 1);
      }
      if (interval <= 0.0) {
        return exit_with_error(argv[0], "--interval must be positive", 1);
      }
    } else if (remaining_args[i] == "--help" || remaining_args[i] == "-h") {
      print_usage(argv[0]);
      rclcpp::shutdown();
      return 0;
    }
  }

  if (topic.empty()) {
    return exit_with_error(argv[0], "Missing required --topic argument", 1);
  }

  auto node =
    std::make_shared<ros2topic_hz::ROS2TopicHz>(rclcpp::NodeOptions(), topic, topic_type, interval);
  rclcpp::spin(node);  // should not return
  rclcpp::shutdown();
  return 0;
}
