#include "rclcpp/rclcpp.hpp"
#include "cpp_srvcli/srv/add_two_ints.hpp"

#include <chrono>
#include <cstdlib>
#include <memory>

using namespace std::chrono_literals;

class AddTwoIntsClient : public rclcpp::Node
{
public:
  AddTwoIntsClient() : Node("add_two_ints_client")
  {
    client_ = this->create_client<cpp_srvcli::srv::AddTwoInts>("add_two_ints");
  }

  void wait_for_service()
  {
    while (!client_->wait_for_service(1s)) {
      RCLCPP_INFO_STREAM(this->get_logger(), "Waiting for the service to come up.");
    }
  }

  void send_request(int64_t a, int64_t b)
  {
    std::shared_ptr<cpp_srvcli::srv::AddTwoInts::Request> request =
      std::make_shared<cpp_srvcli::srv::AddTwoInts::Request>();

    request->a = a;
    request->b = b;

    client_->async_send_request(
      request,
      std::bind(
        &AddTwoIntsClient::handle_response,
        this,
        std::placeholders::_1
      )
    );
  }

private:
  void handle_response(
    rclcpp::Client<cpp_srvcli::srv::AddTwoInts>::SharedFuture future)
  {
    cpp_srvcli::srv::AddTwoInts::Response::SharedPtr response =
      future.get();

    RCLCPP_INFO_STREAM(
      this->get_logger(),
      "Sum: " << response->sum
    );

    rclcpp::shutdown();  // clean exit for a simple demo
  }

  rclcpp::Client<cpp_srvcli::srv::AddTwoInts>::SharedPtr client_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  if (argc != 3) {
    RCLCPP_INFO_STREAM(
      rclcpp::get_logger("rclcpp"),
      "usage: add_two_ints_client X Y"
    );
    return 1;
  }

  std::shared_ptr<AddTwoIntsClient> node =
    std::make_shared<AddTwoIntsClient>();

  node->wait_for_service();

  int64_t a = std::atoll(argv[1]);
  int64_t b = std::atoll(argv[2]);

  node->send_request(a, b);

  rclcpp::spin(node);  // spin once, exit in callback
  return 0;
}
