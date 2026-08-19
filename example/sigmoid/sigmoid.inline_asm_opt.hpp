#ifndef EXAMPLE_SIGMOID_SIGMOID_INLINE_ASM_OPT_HPP
#define EXAMPLE_SIGMOID_SIGMOID_INLINE_ASM_OPT_HPP

#include <cstddef>

namespace example::sigmoid {

struct SigmoidInlineAsmOptConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
  static constexpr std::size_t kPrefetchIters = 2;
};

float sigmoid_scalar_inline_asm_opt(float x) noexcept;
void sigmoid_inline_asm_opt(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::sigmoid

#endif  // EXAMPLE_SIGMOID_SIGMOID_INLINE_ASM_OPT_HPP
