#ifndef EXAMPLE_EXP_EXP_INLINE_ASM_OPT_HPP
#define EXAMPLE_EXP_EXP_INLINE_ASM_OPT_HPP

#include <cstddef>

namespace example::exp {

struct ExpInlineAsmOptConfig {
  static constexpr float kInputMin = -10.0f;
  static constexpr float kInputMax = 10.0f;
  static constexpr float kAbsTolerance = 1.0e-5f;
  static constexpr float kRelTolerance = 1.0e-5f;
  static constexpr std::size_t kPrefetchIters = 2;
};

float exp_scalar_inline_asm_opt(float x) noexcept;

void exp_inline_asm_opt(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::exp

#endif  // EXAMPLE_EXP_EXP_INLINE_ASM_OPT_HPP
