# ros2topic\_hz

Simple ROS2 tool for measuring the publishing frequency of a topic.
Written in C++, it avoids much of the overhead incurred when running ``ros2 topic hz`` and is more reliable for topics that are published at high frequencies and/or carry large messages.

## Supported platforms

Continuous integration testing is done for ROS2 Humble and later distros.

## How to build

Set the following shell variables:

```bash
repo=ros2topic_hz
url=https://github.com/ros-misc-utilities/${repo}.git
```

and follow the [instructions here](https://github.com/ros-misc-utilities/.github/blob/master/docs/build_ros_repository.md)

## How to use

Run like this:
```bash
ros2 run ros2topic_hz ros2topic_hz --topic <topic_name> [--topic-type <topic_type>] [--interval <seconds>]
```

## License

This software is issued under the Apache License Version 2.0.
