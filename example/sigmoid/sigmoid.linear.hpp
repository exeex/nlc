#ifndef EXAMPLE_SIGMOID_SIGMOID_LINEAR_HPP
#define EXAMPLE_SIGMOID_SIGMOID_LINEAR_HPP

#include <cstddef>

namespace example::sigmoid {

struct SigmoidLinearConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
};

float sigmoid_scalar_linear(float x) noexcept;

void sigmoid_linear(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::sigmoid

#endif  // EXAMPLE_SIGMOID_SIGMOID_LINEAR_HPP
