#ifndef EXAMPLE_EXP_EXP_VL_HPP
#define EXAMPLE_EXP_EXP_VL_HPP

#include <cstddef>

namespace example::exp {

struct ExpVlConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
};

float exp_scalar_vl(float x) noexcept;

void exp_vl(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::exp

#endif  // EXAMPLE_EXP_EXP_VL_HPP
