#include <cstdio>
#include <rclcpp/rclcpp.hpp>
#include <cstdlib> // For system()
#include <chrono>
#include <iostream>
#include <sstream>
#include <map>

class Introspection : public rclcpp::Node
{
public:
  Introspection() : Node("introspection_node")
  {
    clearScreen();
    timer_ = create_wall_timer(std::chrono::milliseconds(1000), std::bind(&Introspection::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto nodes = get_node_names();

    log_message_buffer << "\n"
                       << "Available Nodes" << std::endl;
    for (const auto &node : nodes)
    {
      log_message_buffer << "\t" << node << std::endl;
    }

    std::map<std::string, std::vector<std::string>> topic_names;
    try
    {
      topic_names = get_topic_names_and_types();
    }
    catch (const std::runtime_error &e)
    {
      topic_names.clear();
      std::cerr << e.what();
    }

    log_message_buffer << "\n"
                       << "Available Topics" << std::endl;
    if (!topic_names.empty())
    {
      for (const auto &pair : topic_names)
      {
        log_message_buffer << "\t" << pair.first << " with type " << pair.second.at(0) << std::endl;
      }
    }
    clearScreen();
    flushLogBuffer();
  }

  void clearScreen()
  {
    system("clear");
  }

  void flushLogBuffer()
  {
    RCLCPP_WARN(this->get_logger(), "%s", log_message_buffer.str().c_str());
    log_message_buffer.str("");
    log_message_buffer.clear();
  }

  rclcpp::TimerBase::SharedPtr timer_;
  std::ostringstream log_message_buffer;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Introspection>());
  rclcpp::shutdown();
  return 0;
}
