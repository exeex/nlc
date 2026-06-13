#include "exp.intrinsic.hpp"

#include "intrinsics/include/nlc_intrinsics.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace example::exp {
namespace {

constexpr float kLn2 = 0.69314718055994530942f;
constexpr float kInvLn2 = 1.44269504088896340736f;

float bit_cast_u32_to_f32_intrinsic(std::uint32_t bits) noexcept {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

float exp2_integer_scale_intrinsic(int k) noexcept {
  const bool too_large = k > 127;
  if (too_large) {
    return std::numeric_limits<float>::infinity();
  }

  const bool too_small = k < -126;
  if (too_small) {
    return 0.0f;
  }

  const int biased = nlc::add(k, 127);
  const std::uint32_t biased_u32 = static_cast<std::uint32_t>(biased);
  const std::uint32_t exponent = biased_u32 << 23;
  const float scale = bit_cast_u32_to_f32_intrinsic(exponent);
  return scale;
}

nlc::vreg<float> exp_tail_poly_intrinsic(nlc::vreg<float> r) noexcept {
  constexpr float c6 = 1.0f / 720.0f;
  constexpr float c5 = 1.0f / 120.0f;
  constexpr float c4 = 1.0f / 24.0f;
  constexpr float c3 = 1.0f / 6.0f;
  constexpr float c2 = 1.0f / 2.0f;

  const nlc::vreg<float> c6_v = nlc::broadcast(c6);
  const nlc::vreg<float> c5_v = nlc::broadcast(c5);
  const nlc::vreg<float> c4_v = nlc::broadcast(c4);
  const nlc::vreg<float> c3_v = nlc::broadcast(c3);
  const nlc::vreg<float> c2_v = nlc::broadcast(c2);
  const nlc::vreg<float> c1_v = nlc::broadcast(1.0f);

  const nlc::vreg<float> mul_c6 = nlc::mul(r, c6_v);
  const nlc::vreg<float> add_c5 = nlc::add(c5_v, mul_c6);
  const nlc::vreg<float> mul_c5 = nlc::mul(r, add_c5);
  const nlc::vreg<float> add_c4 = nlc::add(c4_v, mul_c5);
  const nlc::vreg<float> mul_c4 = nlc::mul(r, add_c4);
  const nlc::vreg<float> add_c3 = nlc::add(c3_v, mul_c4);
  const nlc::vreg<float> mul_c3 = nlc::mul(r, add_c3);
  const nlc::vreg<float> add_c2 = nlc::add(c2_v, mul_c3);
  const nlc::vreg<float> mul_c2 = nlc::mul(r, add_c2);
  const nlc::vreg<float> add_c1 = nlc::add(c1_v, mul_c2);
  const nlc::vreg<float> mul_c1 = nlc::mul(r, add_c1);
  const nlc::vreg<float> poly = nlc::add(c1_v, mul_c1);
  return poly;
}

float exp_tail_poly_scalar_fallback(float r) noexcept {
  constexpr float c6 = 1.0f / 720.0f;
  constexpr float c5 = 1.0f / 120.0f;
  constexpr float c4 = 1.0f / 24.0f;
  constexpr float c3 = 1.0f / 6.0f;
  constexpr float c2 = 1.0f / 2.0f;

  const float mul_c6 = nlc::mul(r, c6);
  const float add_c5 = nlc::add(c5, mul_c6);
  const float mul_c5 = nlc::mul(r, add_c5);
  const float add_c4 = nlc::add(c4, mul_c5);
  const float mul_c4 = nlc::mul(r, add_c4);
  const float add_c3 = nlc::add(c3, mul_c4);
  const float mul_c3 = nlc::mul(r, add_c3);
  const float add_c2 = nlc::add(c2, mul_c3);
  const float mul_c2 = nlc::mul(r, add_c2);
  const float add_c1 = nlc::add(1.0f, mul_c2);
  const float mul_c1 = nlc::mul(r, add_c1);
  const float poly = nlc::add(1.0f, mul_c1);
  return poly;
}

nlc::vreg<float> exp_vector_intrinsic(nlc::vreg<float> x, std::size_t remaining) noexcept {
  const nlc::vreg<float> inv_ln2 = nlc::broadcast(kInvLn2);
  const nlc::vreg<float> scaled = nlc::mul(x, inv_ln2);
  const nlc::vreg<std::int32_t> k = nlc::round_to_i32_nearest(scaled, remaining);
  const nlc::vreg<float> k_float = nlc::convert_i32_to_f32(k, remaining);
  const nlc::vreg<float> ln2 = nlc::broadcast(kLn2);
  const nlc::vreg<float> k_ln2 = nlc::mul(k_float, ln2);
  const nlc::vreg<float> r = nlc::sub(x, k_ln2);
  const nlc::vreg<float> scale = nlc::exp2_i32_to_f32(k, remaining);
  const nlc::vreg<float> tail = exp_tail_poly_intrinsic(r);
  const nlc::vreg<float> result = nlc::mul(scale, tail);
  return result;
}

bool chunk_has_nonfinite(const float* x, std::size_t active) noexcept {
  for (std::size_t lane = 0; lane < active; ++lane) {
    if (!std::isfinite(x[lane])) {
      return true;
    }
  }
  return false;
}

}  // namespace

float exp_scalar_intrinsic(float x) noexcept {
  const bool is_nan = std::isnan(x);
  if (is_nan) {
    return std::numeric_limits<float>::quiet_NaN();
  }

  const float pos_inf_value = std::numeric_limits<float>::infinity();
  const bool is_pos_inf = x == pos_inf_value;
  if (is_pos_inf) {
    return pos_inf_value;
  }

  const float neg_inf_value = -std::numeric_limits<float>::infinity();
  const bool is_neg_inf = x == neg_inf_value;
  if (is_neg_inf) {
    return 0.0f;
  }

  const float scaled = nlc::mul(x, kInvLn2);
  const int k = static_cast<int>(std::nearbyint(scaled));
  const float k_float = static_cast<float>(k);
  const float k_ln2 = nlc::mul(k_float, kLn2);
  const float r = nlc::sub(x, k_ln2);
  const float scale = exp2_integer_scale_intrinsic(k);
  const float tail = exp_tail_poly_scalar_fallback(r);
  const float result = nlc::mul(scale, tail);
  return result;
}

void exp_intrinsic(const float* x, float* y, std::size_t n) noexcept {
  constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;
  constexpr std::size_t prefetch_iters = ExpIntrinsicConfig::kPrefetchIters;
  for (std::size_t i = 0; i < n; i += lanes) {
    const std::size_t remaining = n - i;
    const std::size_t pf_delta = lanes * prefetch_iters;
    const std::size_t pf_i = nlc::add(i, pf_delta);
    const bool has_prefetch = pf_i < n;
    if (has_prefetch) {
      nlc::prefetch_read(x + pf_i);
      nlc::prefetch_write(y + pf_i);
    }

    const bool tail = remaining < lanes;
    const std::size_t active = tail ? remaining : lanes;

    if (chunk_has_nonfinite(x + i, active)) {
      for (std::size_t lane = 0; lane < active; ++lane) {
        const std::size_t index = nlc::add(i, lane);
        const float x_i = nlc::load(x + index);
        const float y_i = exp_scalar_intrinsic(x_i);
        nlc::store(y + index, y_i);
      }
    } else {
      const nlc::vreg<float> x_v = nlc::load_vreg(x + i, remaining);
      const nlc::vreg<float> y_v = exp_vector_intrinsic(x_v, remaining);
      nlc::store_vreg(y + i, y_v, remaining);
    }
  }
}

}  // namespace example::exp
