#pragma once

#include <array>
#include <cmath>
#include <concepts>

namespace control {

// Two revolute joints in a plane. q2 is relative to the first link, angles in rad.
template <std::floating_point T>
struct Planar2R {
  T l1, l2;  // m

  [[nodiscard]] std::array<T, 2> position(T q1, T q2) const {
    return {l1 * std::cos(q1) + l2 * std::cos(q1 + q2),
            l1 * std::sin(q1) + l2 * std::sin(q1 + q2)};
  }

  // J(q)^T F, mapping a planar end-point force (N) to joint torques (N m).
  [[nodiscard]] std::array<T, 2> torque(T q1, T q2, T fx, T fy) const {
    const auto [x, y] = position(q1, q2);
    return {x * fy - y * fx, l2 * (std::cos(q1 + q2) * fy - std::sin(q1 + q2) * fx)};
  }
};

}  // namespace control
