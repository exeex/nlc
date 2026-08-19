#include "sigmoid.intrinsic.hpp"

#include "intrinsics/include/nlc_intrinsics.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace example::sigmoid {
namespace {

constexpr float kLn2 = 0.69314718055994530942f;
constexpr float kInvLn2 = 1.44269504088896340736f;

float bit_cast_u32_to_f32_intrinsic(std::uint32_t bits) noexcept {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

float exp2_integer_scale_intrinsic(int k) noexcept {
  if (k > 127) return std::numeric_limits<float>::infinity();
  if (k < -126) return 0.0f;
  const int biased = nlc::add(k, 127);
  const std::uint32_t exponent = static_cast<std::uint32_t>(biased) << 23;
  return bit_cast_u32_to_f32_intrinsic(exponent);
}

float exp_tail_poly_scalar(float r) noexcept {
  const float mul_c6 = nlc::mul(r, 1.0f / 720.0f);
  const float add_c5 = nlc::add(1.0f / 120.0f, mul_c6);
  const float mul_c5 = nlc::mul(r, add_c5);
  const float add_c4 = nlc::add(1.0f / 24.0f, mul_c5);
  const float mul_c4 = nlc::mul(r, add_c4);
  const float add_c3 = nlc::add(1.0f / 6.0f, mul_c4);
  const float mul_c3 = nlc::mul(r, add_c3);
  const float add_c2 = nlc::add(0.5f, mul_c3);
  const float mul_c2 = nlc::mul(r, add_c2);
  const float add_c1 = nlc::add(1.0f, mul_c2);
  const float mul_c1 = nlc::mul(r, add_c1);
  return nlc::add(1.0f, mul_c1);
}

float exp_approx_scalar(float x) noexcept {
  const float scaled = nlc::mul(x, kInvLn2);
  const int k = static_cast<int>(std::nearbyint(scaled));
  const float k_float = static_cast<float>(k);
  const float r = nlc::sub(x, nlc::mul(k_float, kLn2));
  return nlc::mul(exp2_integer_scale_intrinsic(k), exp_tail_poly_scalar(r));
}

nlc::vreg<float> exp_vector(nlc::vreg<float> x,
                            std::size_t remaining) noexcept {
  const nlc::vreg<float> inv_ln2 = nlc::broadcast(kInvLn2);
  const nlc::vreg<float> scaled = nlc::mul(x, inv_ln2, remaining);
  const nlc::vreg<std::int32_t> k =
      nlc::round_to_i32_nearest(scaled, remaining);
  const nlc::vreg<float> k_float = nlc::convert_i32_to_f32(k, remaining);
  const nlc::vreg<float> ln2 = nlc::broadcast(kLn2);
  const nlc::vreg<float> r =
      nlc::sub(x, nlc::mul(k_float, ln2, remaining), remaining);
  const nlc::vreg<float> scale = nlc::exp2_i32_to_f32(k, remaining);
  const nlc::vreg<float> c6 = nlc::broadcast(1.0f / 720.0f);
  const nlc::vreg<float> c5 = nlc::broadcast(1.0f / 120.0f);
  const nlc::vreg<float> c4 = nlc::broadcast(1.0f / 24.0f);
  const nlc::vreg<float> c3 = nlc::broadcast(1.0f / 6.0f);
  const nlc::vreg<float> c2 = nlc::broadcast(0.5f);
  const nlc::vreg<float> one = nlc::broadcast(1.0f);
  const nlc::vreg<float> p5 = nlc::add(c5, nlc::mul(r, c6, remaining), remaining);
  const nlc::vreg<float> p4 = nlc::add(c4, nlc::mul(r, p5, remaining), remaining);
  const nlc::vreg<float> p3 = nlc::add(c3, nlc::mul(r, p4, remaining), remaining);
  const nlc::vreg<float> p2 = nlc::add(c2, nlc::mul(r, p3, remaining), remaining);
  const nlc::vreg<float> p1 = nlc::add(one, nlc::mul(r, p2, remaining), remaining);
  const nlc::vreg<float> tail = nlc::add(one, nlc::mul(r, p1, remaining), remaining);
  return nlc::mul(scale, tail, remaining);
}

bool chunk_has_nonfinite(const float* x, std::size_t active) noexcept {
  for (std::size_t lane = 0; lane < active; ++lane) {
    if (!std::isfinite(x[lane])) return true;
  }
  return false;
}

}  // namespace

float sigmoid_scalar_intrinsic(float x) noexcept {
  if (std::isnan(x)) return std::numeric_limits<float>::quiet_NaN();
  if (x == std::numeric_limits<float>::infinity()) return 1.0f;
  if (x == -std::numeric_limits<float>::infinity()) return 0.0f;
  if (x >= 0.0f) {
    const float e = exp_approx_scalar(nlc::sub(0.0f, x));
    return nlc::div(1.0f, nlc::add(1.0f, e));
  }
  const float e = exp_approx_scalar(x);
  return nlc::div(e, nlc::add(1.0f, e));
}

void sigmoid_intrinsic(const float* x, float* y, std::size_t n) noexcept {
  constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;
  constexpr std::size_t pf_iters = SigmoidIntrinsicConfig::kPrefetchIters;
  for (std::size_t i = 0; i < n; i += lanes) {
    const std::size_t remaining = n - i;
    const std::size_t pf_i = nlc::add(i, lanes * pf_iters);
    if (pf_i < n) {
      nlc::prefetch_read(x + pf_i);
      nlc::prefetch_write(y + pf_i);
    }
    const std::size_t active = remaining < lanes ? remaining : lanes;
    if (chunk_has_nonfinite(x + i, active)) {
      for (std::size_t lane = 0; lane < active; ++lane) {
        const std::size_t index = nlc::add(i, lane);
        nlc::store(y + index, sigmoid_scalar_intrinsic(nlc::load(x + index)));
      }
      continue;
    }
    const nlc::vreg<float> x_v = nlc::load_vreg(x + i, remaining);
    const nlc::vreg<float> zero = nlc::broadcast(0.0f);
    const nlc::vreg<float> neg_x = nlc::sub(zero, x_v, remaining);
    const nlc::vreg<float> e = exp_vector(neg_x, remaining);
    const nlc::vreg<float> one = nlc::broadcast(1.0f);
    const nlc::vreg<float> denominator = nlc::add(one, e, remaining);
    const nlc::vreg<float> result = nlc::div(one, denominator, remaining);
    nlc::store_vreg(y + i, result, remaining);
  }
}

}  // namespace example::sigmoid
