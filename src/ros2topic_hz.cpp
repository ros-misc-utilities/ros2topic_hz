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

#include "ros2topic_hz/ros2topic_hz.hpp"

#include <memory>
#include <rclcpp/rclcpp.hpp>

namespace ros2topic_hz
{
ROS2TopicHz::ROS2TopicHz(
  const rclcpp::NodeOptions & options, const std::string & topic, const std::string & topic_type,
  double interval)
: Node("ros2topic_hz", options)
{
  const auto topic_map = this->get_topic_names_and_types();
  for (const auto & [topic_name, topic_types] : topic_map) {
    if (topic_types.size() != 1 && topic_type.empty()) {
      RCLCPP_WARN_STREAM(
        this->get_logger(),
        "topic " << topic_name << " has multiple types, specify one with --topic-type");
      throw std::runtime_error("topic has multiple types, specify one with --topic-type");
    } else {
      for (const auto & tt : topic_types) {
        if (topic_name == topic && (topic_type.empty() || topic_type == tt)) {
          subscribeToTopic(topic, tt, interval);
          return;
        }
      }
    }
  }
  if (topic_type.empty()) {
    RCLCPP_ERROR_STREAM(this->get_logger(), "topic " << topic << " not found");
  } else {
    RCLCPP_ERROR_STREAM(
      this->get_logger(), "topic " << topic << " of type " << topic_type << " not found");
  }
  throw std::runtime_error("topic " + topic + " not found ");
}

void ROS2TopicHz::subscribeToTopic(
  const std::string & topic, const std::string & topic_type, double interval)
{
  sub_ = this->create_generic_subscription(
    topic, topic_type, rclcpp::QoS(10),
    [this](std::shared_ptr<rclcpp::SerializedMessage> msg) { this->gotMessage(msg); });
  last_time_ = this->get_clock()->now();
  statistics_timer_ = rclcpp::create_timer(
    this, get_clock(), rclcpp::Duration::from_seconds(interval),
    std::bind(&ROS2TopicHz::statisticsTimerExpired, this));
}

void ROS2TopicHz::statisticsTimerExpired()
{
  const auto t = this->get_clock()->now();
  const double timeSinceLast = (t - last_time_).seconds();
  const double f = static_cast<double>(num_messages_) / (timeSinceLast > 0 ? timeSinceLast : 1.0);
  RCLCPP_INFO(
    this->get_logger(), "%s msgs: %5zu, rate: %6.3f Hz", sub_->get_topic_name(), num_messages_, f);
  num_messages_ = 0;
  last_time_ = t;
}

void ROS2TopicHz::gotMessage(std::shared_ptr<rclcpp::SerializedMessage>) { num_messages_++; }

ROS2TopicHz::~ROS2TopicHz()
{
  sub_.reset();
  if (statistics_timer_) {
    statistics_timer_->cancel();
  }
}
}  // namespace ros2topic_hz
