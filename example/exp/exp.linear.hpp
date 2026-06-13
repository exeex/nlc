#ifndef EXAMPLE_EXP_EXP_LINEAR_HPP
#define EXAMPLE_EXP_EXP_LINEAR_HPP

#include <cstddef>

namespace example::exp {

struct ExpLinearConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
};

float exp_scalar_linear(float x) noexcept;

void exp_linear(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::exp

#endif  // EXAMPLE_EXP_EXP_LINEAR_HPP
