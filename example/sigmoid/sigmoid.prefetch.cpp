#include "sigmoid.prefetch.hpp"

#include "../../intrinsics/include/nlc_intrinsics.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace example::sigmoid {
namespace {

constexpr float kLn2 = 0.69314718055994530942f;
constexpr float kInvLn2 = 1.44269504088896340736f;

float bit_cast_u32_to_f32_prefetch(std::uint32_t bits) noexcept {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

float exp2_integer_scale_prefetch(int k) noexcept {
  const bool too_large = k > 127;
  if (too_large) {
    return std::numeric_limits<float>::infinity();
  }

  const bool too_small = k < -126;
  if (too_small) {
    return 0.0f;
  }

  const int biased = k + 127;
  const std::uint32_t biased_u32 = static_cast<std::uint32_t>(biased);
  const std::uint32_t exponent = biased_u32 << 23;
  const float scale = bit_cast_u32_to_f32_prefetch(exponent);
  return scale;
}

float exp_tail_poly_prefetch(float r) noexcept {
  constexpr float c6 = 1.0f / 720.0f;
  constexpr float c5 = 1.0f / 120.0f;
  constexpr float c4 = 1.0f / 24.0f;
  constexpr float c3 = 1.0f / 6.0f;
  constexpr float c2 = 1.0f / 2.0f;

  const float mul_c6 = r * c6;
  const float add_c5 = c5 + mul_c6;
  const float mul_c5 = r * add_c5;
  const float add_c4 = c4 + mul_c5;
  const float mul_c4 = r * add_c4;
  const float add_c3 = c3 + mul_c4;
  const float mul_c3 = r * add_c3;
  const float add_c2 = c2 + mul_c3;
  const float mul_c2 = r * add_c2;
  const float add_c1 = 1.0f + mul_c2;
  const float mul_c1 = r * add_c1;
  const float poly = 1.0f + mul_c1;
  return poly;
}

float exp_approx_prefetch(float x) noexcept {
  const float scaled = x * kInvLn2;
  const float rounded = std::nearbyint(scaled);
  const int k = static_cast<int>(rounded);
  const float k_float = static_cast<float>(k);
  const float k_ln2 = k_float * kLn2;
  const float r = x - k_ln2;
  const float scale = exp2_integer_scale_prefetch(k);
  const float tail = exp_tail_poly_prefetch(r);
  const float result = scale * tail;
  return result;
}

}  // namespace

float sigmoid_scalar_prefetch(float x) noexcept {
  const bool is_nan = std::isnan(x);
  if (is_nan) {
    return std::numeric_limits<float>::quiet_NaN();
  }

  const float pos_inf_value = std::numeric_limits<float>::infinity();
  const bool is_pos_inf = x == pos_inf_value;
  if (is_pos_inf) {
    return 1.0f;
  }

  const float infinity_value = std::numeric_limits<float>::infinity();
  const float neg_inf_value = -infinity_value;
  const bool is_neg_inf = x == neg_inf_value;
  if (is_neg_inf) {
    return 0.0f;
  }

  const bool is_nonnegative = x >= 0.0f;
  if (is_nonnegative) {
    const float neg_x = -x;
    const float e = exp_approx_prefetch(neg_x);
    const float denominator = 1.0f + e;
    const float result = 1.0f / denominator;
    return result;
  }

  const float e = exp_approx_prefetch(x);
  const float denominator = 1.0f + e;
  const float result = e / denominator;
  return result;
}

void sigmoid_prefetch(const float* x, float* y, std::size_t n) noexcept {
  constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;
  constexpr std::size_t prefetch_iters =
      SigmoidPrefetchConfig::kPrefetchIters;
  for (std::size_t i = 0; i < n; i += lanes) {
    const std::size_t remaining = n - i;
    const std::size_t pf_i = i + lanes * prefetch_iters;
    const bool has_prefetch = pf_i < n;
    if (has_prefetch) {
      nlc::prefetch_read(x + pf_i);
      nlc::prefetch_write(y + pf_i);
    }

    const bool tail = remaining < lanes;
    const std::size_t active = tail ? remaining : lanes;

    for (std::size_t lane = 0; lane < active; ++lane) {
      const std::size_t index = i + lane;
      const float x_i = x[index];
      const float y_i = sigmoid_scalar_prefetch(x_i);
      y[index] = y_i;
    }
  }
}

}  // namespace example::sigmoid
