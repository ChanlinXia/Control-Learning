#include <cmath>
#include <memory>
#include <stdexcept>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <std_msgs/msg/float64.hpp>
#include "control/pid.hpp"

using State = sensor_msgs::msg::JointState;
using Torque = std_msgs::msg::Float64;

class SpeedController : public rclcpp::Node {
 public:
  SpeedController() : Node("speed_pi"),
      target_(declare_parameter<double>("target", 6.0)),
      pi_({declare_parameter<double>("kp", 0.10),
           declare_parameter<double>("ki", 0.30), 0.0, 0.40}) {
    if (!std::isfinite(target_)) throw std::invalid_argument("target must be finite");
    command_ = create_publisher<Torque>("/model/motor/joint/shaft/cmd_force", 1);
    state_ = create_subscription<State>("/motor/state", rclcpp::SensorDataQoS().keep_last(1),
        [this](const State& state) { step(state); });
    RCLCPP_INFO(get_logger(), "Simulation target %.2f rad/s", target_);
  }

 private:
  void step(const State& state) {
    // Use simulated sensor time, independent of the host rendering rate.
    const rclcpp::Time stamp(state.header.stamp);
    const double dt = (stamp - last_).seconds();
    last_ = stamp;
    Torque torque;
    if (state.name.size() == 1 && state.name[0] == "shaft" &&
        state.velocity.size() == 1 && dt > 0.0 && dt <= 0.1) {
      torque.data = pi_.update(target_ - state.velocity[0], 0.0, dt);
    } else {
      pi_.reset();
      torque.data = 0.0;
    }
    command_->publish(torque);
  }

  double target_;
  control::Pid<double> pi_;
  rclcpp::Time last_{0, 0, RCL_ROS_TIME};
  rclcpp::Publisher<Torque>::SharedPtr command_;
  rclcpp::Subscription<State>::SharedPtr state_;
};

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SpeedController>());
  rclcpp::shutdown();
}
