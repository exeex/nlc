#ifndef EXAMPLE_SIGMOID_SIGMOID_VL_HPP
#define EXAMPLE_SIGMOID_SIGMOID_VL_HPP

#include <cstddef>

namespace example::sigmoid {

struct SigmoidVlConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
};

float sigmoid_scalar_vl(float x) noexcept;

void sigmoid_vl(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::sigmoid

#endif  // EXAMPLE_SIGMOID_SIGMOID_VL_HPP
