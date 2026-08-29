// -*-c++-*---------------------------------------------------------------------------------------
// Copyright 2026 Bernd Pfrommer <bernd.pfrommer@gmail.com>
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

#ifndef ROS2TOPIC_HZ__ROS2TOPIC_HZ_HPP_
#define ROS2TOPIC_HZ__ROS2TOPIC_HZ_HPP_

#include <rclcpp/rclcpp.hpp>
#include <string>

namespace ros2topic_hz
{

class ROS2TopicHz : public rclcpp::Node
{
public:
  explicit ROS2TopicHz(
    const rclcpp::NodeOptions & options, const std::string & topic, const std::string & topic_type,
    double interval);
  ~ROS2TopicHz();

private:
  void subscribeToTopic(const std::string & topic, const std::string & topic_type, double interval);
  void gotMessage(std::shared_ptr<rclcpp::SerializedMessage> msg);
  void statisticsTimerExpired();
  // --------------- variables -----------------
  std::shared_ptr<rclcpp::GenericSubscription> sub_;
  size_t num_messages_{0};
  rclcpp::Time last_time_;
  rclcpp::TimerBase::SharedPtr statistics_timer_;
};
}  // namespace ros2topic_hz

#endif  // ROS2TOPIC_HZ__ROS2TOPIC_HZ_HPP_
