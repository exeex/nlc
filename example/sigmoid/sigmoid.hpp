#ifndef EXAMPLE_SIGMOID_SIGMOID_HPP
#define EXAMPLE_SIGMOID_SIGMOID_HPP

#include <cstddef>

namespace example::sigmoid {

void sigmoid(const float* x, float* y, std::size_t n) noexcept;

}  // namespace example::sigmoid

#endif  // EXAMPLE_SIGMOID_SIGMOID_HPP
