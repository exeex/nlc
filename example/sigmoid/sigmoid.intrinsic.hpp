#ifndef EXAMPLE_SIGMOID_SIGMOID_INTRINSIC_HPP
#define EXAMPLE_SIGMOID_SIGMOID_INTRINSIC_HPP

#include <cstddef>

namespace example::sigmoid {

struct SigmoidIntrinsicConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
  static constexpr std::size_t kPrefetchIters = 2;
};

float sigmoid_scalar_intrinsic(float x) noexcept;
void sigmoid_intrinsic(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::sigmoid

#endif  // EXAMPLE_SIGMOID_SIGMOID_INTRINSIC_HPP
