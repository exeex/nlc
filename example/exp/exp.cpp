#include "exp.hpp"

#include "exp.inline_asm_opt.hpp"

namespace example::exp {

void exp(const float* x, float* y, std::size_t n) noexcept {
  exp_inline_asm_opt(x, y, n);
}

}  // namespace example::exp
