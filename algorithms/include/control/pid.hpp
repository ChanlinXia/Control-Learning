#pragma once

#include <algorithm>
#include <cmath>
#include <concepts>

namespace control {

// Scalar controller. Pass a measured rate instead of differentiating a setpoint step.
template <std::floating_point T>
class Pid {
 public:
  struct Gains {
    T kp, ki, kd, limit;
  };

  constexpr explicit Pid(Gains gains) : g_(gains) {}

  void reset() noexcept { integral_ = T{}; }

  [[nodiscard]] T update(T error, T measured_rate, T dt) noexcept {
    if (!(dt > 0 && g_.limit > 0) || !std::isfinite(dt) || !std::isfinite(error)
        || !std::isfinite(measured_rate) || !std::isfinite(g_.limit)) {
      reset();
      return T{};
    }
    const T pd = g_.kp * error - g_.kd * measured_rate;
    const T increment = g_.ki * error * dt;
    if (!std::isfinite(pd) || !std::isfinite(increment)) {
      reset();
      return T{};
    }
    // Only integrate up to the available output headroom. Allow unwinding.
    const T output = pd + integral_;
    const T step = std::clamp(increment, std::min(T{}, -g_.limit - output),
                                         std::max(T{},  g_.limit - output));
    integral_ = std::clamp(integral_ + step, -g_.limit, g_.limit);
    return std::clamp(pd + integral_, -g_.limit, g_.limit);
  }

 private:
  Gains g_;
  T integral_{};
};

}  // namespace control
