#include "rclcpp/rclcpp.hpp"
#include "cpp_srvcli/srv/add_two_ints.hpp"

#include <memory>

class AddTwoIntsServer : public rclcpp::Node
{
public:
  AddTwoIntsServer() : Node("add_two_ints_server")
  {
    service_ = this->create_service<cpp_srvcli::srv::AddTwoInts>(
      "add_two_ints",
      std::bind(&AddTwoIntsServer::add, this, std::placeholders::_1, std::placeholders::_2)
    );

    RCLCPP_INFO_STREAM(this->get_logger(), "Ready to add two ints.");
  }

private:
  void add(
    const std::shared_ptr<cpp_srvcli::srv::AddTwoInts::Request> request,
    std::shared_ptr<cpp_srvcli::srv::AddTwoInts::Response> response)
  {
    response->sum = request->a + request->b;

    RCLCPP_INFO_STREAM(
      this->get_logger(),
      "Incoming request a=" << request->a << " b=" << request->b
    );

    RCLCPP_INFO_STREAM(
      this->get_logger(),
      "Sending back response sum=" << response->sum
    );
  }

  rclcpp::Service<cpp_srvcli::srv::AddTwoInts>::SharedPtr service_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AddTwoIntsServer>());
  rclcpp::shutdown();
  return 0;
}
