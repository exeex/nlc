#ifndef EXAMPLE_EXP_EXP_INLINE_ASM_HPP
#define EXAMPLE_EXP_EXP_INLINE_ASM_HPP

#include <cstddef>

namespace example::exp {

struct ExpInlineAsmConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
  static constexpr std::size_t kPrefetchIters = 2;
};

float exp_scalar_inline_asm(float x) noexcept;

void exp_inline_asm(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::exp

#endif  // EXAMPLE_EXP_EXP_INLINE_ASM_HPP
