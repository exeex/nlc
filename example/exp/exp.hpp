#ifndef EXAMPLE_EXP_EXP_HPP
#define EXAMPLE_EXP_EXP_HPP

#include <cstddef>

namespace example::exp {

void exp(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::exp

#endif  // EXAMPLE_EXP_EXP_HPP
