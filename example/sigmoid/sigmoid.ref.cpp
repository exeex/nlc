#include "sigmoid.ref.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace example::sigmoid {
namespace {

constexpr float kLn2 = 0.69314718055994530942f;
constexpr float kInvLn2 = 1.44269504088896340736f;

float bit_cast_u32_to_f32(std::uint32_t bits) noexcept {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

float exp2_integer_scale(int k) noexcept {
  if (k > 127) {
    return std::numeric_limits<float>::infinity();
  }
  if (k < -126) {
    return 0.0f;
  }

  const std::uint32_t exponent = static_cast<std::uint32_t>(k + 127) << 23;
  return bit_cast_u32_to_f32(exponent);
}

float exp_tail_poly(float r) noexcept {
  // Degree-6 Taylor polynomial for exp(r), matching example/exp, with r in
  // approximately [-ln(2)/2, ln(2)/2] after nearest-integer reduction.
  constexpr float c6 = 1.0f / 720.0f;
  constexpr float c5 = 1.0f / 120.0f;
  constexpr float c4 = 1.0f / 24.0f;
  constexpr float c3 = 1.0f / 6.0f;
  constexpr float c2 = 1.0f / 2.0f;

  return 1.0f + r * (1.0f + r * (c2 + r * (c3 + r * (c4 + r * (c5 + r * c6)))));
}

float exp_approx(float x) noexcept {
  const int k = static_cast<int>(std::nearbyint(x * kInvLn2));
  const float r = x - static_cast<float>(k) * kLn2;
  return exp2_integer_scale(k) * exp_tail_poly(r);
}

}  // namespace

float sigmoid_scalar_ref(float x) noexcept {
  if (std::isnan(x)) {
    return std::numeric_limits<float>::quiet_NaN();
  }
  if (x == std::numeric_limits<float>::infinity()) {
    return 1.0f;
  }
  if (x == -std::numeric_limits<float>::infinity()) {
    return 0.0f;
  }

  if (x >= 0.0f) {
    const float e = exp_approx(-x);
    return 1.0f / (1.0f + e);
  }

  const float e = exp_approx(x);
  return e / (1.0f + e);
}

void sigmoid_ref(const float* x, float* y, std::size_t n) noexcept {
  for (std::size_t i = 0; i < n; ++i) {
    y[i] = sigmoid_scalar_ref(x[i]);
  }
}

}  // namespace example::sigmoid
