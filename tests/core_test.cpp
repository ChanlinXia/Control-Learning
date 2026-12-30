#include <cmath>
#include <iostream>
#include <limits>
#include <numbers>
#include "control/pid.hpp"
#include "control/planar_2r.hpp"

static_assert(__cplusplus >= 202002L);
int failures = 0;

void check(double actual, double expected, const char* name) {
  if (!(std::abs(actual - expected) < 1e-6)) {
    std::cerr << name << " expected " << expected << ", got " << actual << '\n';
    ++failures;
  }
}

int main() {
  control::Pid<float> pi({1, 2, 0, 3});
  check(pi.update(1, 0, 0.5f), 2, "integral");
  check(pi.update(0, 0, 0), 0, "invalid dt");
  for (int i = 0; i < 100; ++i) check(pi.update(5, 0, 1), 3, "saturated");
  check(pi.update(0, 0, 1), 0, "no windup");
  check(pi.update(-1, 0, 0.25f), -1.5, "reverse");
  check(pi.update(std::numeric_limits<float>::quiet_NaN(), 0, 1), 0, "invalid sample");
  check(pi.update(0, 0, 1), 0, "cleared integral");
  control::Pid<double> pd({16, 0, 4, 20});
  check(pd.update(1, 1, 0.05), 12, "velocity feedback");

  control::Planar2R<double> links{0.3, 0.2};
  constexpr double half_pi = std::numbers::pi / 2;
  const auto [x, y] = links.position(0, half_pi);
  check(x, 0.3, "arm x");
  check(y, 0.2, "arm y");
  const auto [hip, knee] = links.torque(0, half_pi, 5, 10);
  check(hip, 2, "hip torque");
  check(knee, -1, "knee torque");
  return failures != 0;
}
