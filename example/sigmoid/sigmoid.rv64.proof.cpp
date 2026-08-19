#include "sigmoid.hpp"
#include "sigmoid.ref.hpp"

#include "intrinsics/include/nlc_intrinsics.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace {

bool same_result(float actual, float expected) {
  if (std::isnan(expected)) return std::isnan(actual);
  if (std::isinf(expected)) return actual == expected;
  const float abs_error = std::fabs(actual - expected);
  const float scale = std::fabs(expected);
  return abs_error <= 1.0e-5f || abs_error <= 1.0e-5f * scale;
}

}  // namespace

int main() {
  std::vector<float> input = {
      std::numeric_limits<float>::quiet_NaN(),
      std::numeric_limits<float>::infinity(),
      -std::numeric_limits<float>::infinity(),
      0.0f, -0.0f,
      std::numeric_limits<float>::denorm_min(),
      -std::numeric_limits<float>::denorm_min(),
      -10.0f, -1.0f, -0.69314718055994530942f,
      -0.34657359027997265471f, 0.34657359027997265471f,
      0.69314718055994530942f, 1.0f, 10.0f,
  };
  std::mt19937 rng(0);
  std::uniform_real_distribution<float> dist(-10.0f, 10.0f);
  for (int i = 0; i < 1024; ++i) input.push_back(dist(rng));

  constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;
  for (std::size_t n = 0; n <= 2 * lanes + 3; ++n) {
    std::vector<float> x(n);
    for (std::size_t i = 0; i < n; ++i) x[i] = input[i % input.size()];
    std::vector<float> ref(n);
    std::vector<float> actual(n, -123.0f);
    example::sigmoid::sigmoid_ref(x.data(), ref.data(), n);
    example::sigmoid::sigmoid(x.data(), actual.data(), n);
    for (std::size_t i = 0; i < n; ++i) {
      if (!same_result(actual[i], ref[i])) {
        std::cerr << "mismatch n=" << n << " i=" << i << " x=" << x[i]
                  << " actual=" << actual[i] << " ref=" << ref[i] << '\n';
        return EXIT_FAILURE;
      }
    }
  }
  return EXIT_SUCCESS;
}
