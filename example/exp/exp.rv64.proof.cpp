#include "exp.inline_asm_opt.hpp"
#include "exp.ref.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace {

bool same_result(float actual, float expected) {
  if (std::isnan(expected)) {
    return std::isnan(actual);
  }
  if (std::isinf(expected)) {
    return actual == expected;
  }
  return actual == expected;
}

}  // namespace

int main() {
  std::vector<float> input = {
      std::numeric_limits<float>::quiet_NaN(),
      std::numeric_limits<float>::infinity(),
      -std::numeric_limits<float>::infinity(),
      0.0f,
      -0.0f,
      std::numeric_limits<float>::denorm_min(),
      -std::numeric_limits<float>::denorm_min(),
      -10.0f,
      -1.0f,
      -0.69314718055994530942f,
      -0.34657359027997265471f,
      0.34657359027997265471f,
      0.69314718055994530942f,
      1.0f,
      10.0f,
  };

  std::mt19937 rng(0);
  std::uniform_real_distribution<float> dist(example::exp::ExpRefConfig::kInputMin,
                                             example::exp::ExpRefConfig::kInputMax);
  for (int i = 0; i < 128; ++i) {
    input.push_back(dist(rng));
  }

  for (std::size_t n = 0; n <= 67; ++n) {
    std::vector<float> x;
    x.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
      x.push_back(input[i % input.size()]);
    }

    std::vector<float> ref(n);
    std::vector<float> actual(n, -123.0f);
    example::exp::exp_ref(x.data(), ref.data(), n);
    example::exp::exp_inline_asm_opt(x.data(), actual.data(), n);

    for (std::size_t i = 0; i < n; ++i) {
      if (!same_result(actual[i], ref[i])) {
        std::cerr << "mismatch n=" << n << " i=" << i << " x=" << x[i]
                  << " actual=" << actual[i] << " ref=" << ref[i] << "\n";
        return EXIT_FAILURE;
      }
    }
  }

  return EXIT_SUCCESS;
}
