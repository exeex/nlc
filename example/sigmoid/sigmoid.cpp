#include "sigmoid.hpp"

#include "sigmoid.inline_asm_opt.hpp"

namespace example::sigmoid {

void sigmoid(const float* x, float* y, std::size_t n) noexcept {
  sigmoid_inline_asm_opt(x, y, n);
}

}  // namespace example::sigmoid
