// 1 kg 直线小车，从静止开始跟踪 1 m 的位置指令。
#include <Eigen/Core>
#include "control/pid.hpp"
#include <iomanip>
#include <iostream>

int main() {
    constexpr double kp = 16.0;
    constexpr double kd = 4.0;
    constexpr double dt = 0.05;  // 控制周期，单位 s
    control::Pid<double> controller({kp, 0.0, kd, 100.0});
    Eigen::Vector2d state = Eigen::Vector2d::Zero();  // 位置、速度

    std::cout << std::setprecision(12)
              << "time,position,velocity,kp,kd\n";
    for (int k = 0; k * dt <= 4.0; ++k) {
        const double x = state[0], v = state[1];
        std::cout << k * dt << ',' << x << ',' << v << ',' << kp << ',' << kd << '\n';
        // 速度反馈避免目标阶跃引起微分冲击。每个采样周期内保持力不变。
        const double force = controller.update(1.0 - x, v, dt);
        const double a = force / 1.0;
        state << x + v * dt + 0.5 * a * dt * dt, v + a * dt;
    }
}
