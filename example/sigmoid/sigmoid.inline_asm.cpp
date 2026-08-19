#include "sigmoid.inline_asm.hpp"

#include "intrinsics/include/nlc_intrinsics_rvv.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace example::sigmoid {
namespace {

constexpr float kLn2 = 0.69314718055994530942f;
constexpr float kInvLn2 = 1.44269504088896340736f;

float bit_cast_u32_to_f32_inline_asm(std::uint32_t bits) noexcept {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

float exp2_integer_scale_inline_asm(int k) noexcept {
  if (k > 127) return std::numeric_limits<float>::infinity();
  if (k < -126) return 0.0f;
  const int biased = k + 127;
  const std::uint32_t exponent = static_cast<std::uint32_t>(biased) << 23;
  return bit_cast_u32_to_f32_inline_asm(exponent);
}

float exp_tail_poly_scalar(float r) noexcept {
  const float mul_c6 = r * (1.0f / 720.0f);
  const float add_c5 = (1.0f / 120.0f) + mul_c6;
  const float mul_c5 = r * add_c5;
  const float add_c4 = (1.0f / 24.0f) + mul_c5;
  const float mul_c4 = r * add_c4;
  const float add_c3 = (1.0f / 6.0f) + mul_c4;
  const float mul_c3 = r * add_c3;
  const float add_c2 = 0.5f + mul_c3;
  const float mul_c2 = r * add_c2;
  const float add_c1 = 1.0f + mul_c2;
  const float mul_c1 = r * add_c1;
  return 1.0f + mul_c1;
}

float exp_approx_scalar(float x) noexcept {
  const float scaled = x * kInvLn2;
  const int k = static_cast<int>(std::nearbyint(scaled));
  const float k_float = static_cast<float>(k);
  const float r = x - k_float * kLn2;
  return exp2_integer_scale_inline_asm(k) * exp_tail_poly_scalar(r);
}

nlc::vreg<float> exp_vector_inline_asm(nlc::vreg<float> x,
                                       std::size_t remaining) noexcept {
  // NLC intrinsic: const nlc::vreg<float> inv_ln2 = nlc::broadcast(kInvLn2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> inv_ln2;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(inv_ln2) : "f"(kInvLn2));
  // NLC intrinsic: const nlc::vreg<float> scaled = nlc::mul(x, inv_ln2, remaining);
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
  nlc::vreg<float> scaled;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(scaled) : "vr"(x), "vr"(inv_ln2));
  // NLC intrinsic: const nlc::vreg<std::int32_t> k = nlc::round_to_i32_nearest(scaled, remaining);
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
  nlc::vreg<std::int32_t> k;
  asm volatile("vfcvt.x.f.v %0, %1" : "=vr"(k) : "vr"(scaled));
  // NLC intrinsic: const nlc::vreg<float> k_float = nlc::convert_i32_to_f32(k, remaining);
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
  nlc::vreg<float> k_float;
  asm volatile("vfcvt.f.x.v %0, %1" : "=vr"(k_float) : "vr"(k));
  // NLC intrinsic: const nlc::vreg<float> ln2 = nlc::broadcast(kLn2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> ln2;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(ln2) : "f"(kLn2));
  // NLC intrinsic: nlc::mul(k_float, ln2, remaining)
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
  nlc::vreg<float> k_ln2;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(k_ln2) : "vr"(k_float), "vr"(ln2));
  // NLC intrinsic: const nlc::vreg<float> r = nlc::sub(x, k_ln2, remaining);
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
  nlc::vreg<float> r;
  asm volatile("vfsub.vv %0, %1, %2" : "=vr"(r) : "vr"(x), "vr"(k_ln2));
  // NLC intrinsic: const nlc::vreg<float> scale = nlc::exp2_i32_to_f32(k, remaining);
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
  nlc::vreg<std::int32_t> biased;
  asm volatile("vadd.vx %0, %1, %2" : "=vr"(biased) : "vr"(k), "r"(127));
  nlc::vreg<std::int32_t> exponent_bits;
  asm volatile("vsll.vi %0, %1, 23" : "=vr"(exponent_bits) : "vr"(biased));
  nlc::vreg<float> scale;
  asm volatile("vmv.v.v %0, %1" : "=vr"(scale) : "vr"(exponent_bits));

#define SIGMOID_BROADCAST(name, value)                             \
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");            \
  nlc::vreg<float> name;                                           \
  asm volatile("vfmv.v.f %0, %1" : "=vr"(name) : "f"(value))
  // NLC intrinsic: const nlc::vreg<float> c6 = nlc::broadcast(1.0f / 720.0f);
  SIGMOID_BROADCAST(c6, 1.0f / 720.0f);
  // NLC intrinsic: const nlc::vreg<float> c5 = nlc::broadcast(1.0f / 120.0f);
  SIGMOID_BROADCAST(c5, 1.0f / 120.0f);
  // NLC intrinsic: const nlc::vreg<float> c4 = nlc::broadcast(1.0f / 24.0f);
  SIGMOID_BROADCAST(c4, 1.0f / 24.0f);
  // NLC intrinsic: const nlc::vreg<float> c3 = nlc::broadcast(1.0f / 6.0f);
  SIGMOID_BROADCAST(c3, 1.0f / 6.0f);
  // NLC intrinsic: const nlc::vreg<float> c2 = nlc::broadcast(0.5f);
  SIGMOID_BROADCAST(c2, 0.5f);
  // NLC intrinsic: const nlc::vreg<float> one = nlc::broadcast(1.0f);
  SIGMOID_BROADCAST(one, 1.0f);
#undef SIGMOID_BROADCAST

#define SIGMOID_MUL(name, lhs, rhs)                                \
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining)); \
  nlc::vreg<float> name;                                           \
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(name) : "vr"(lhs), "vr"(rhs))
#define SIGMOID_ADD(name, lhs, rhs)                                \
  asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining)); \
  nlc::vreg<float> name;                                           \
  asm volatile("vfadd.vv %0, %1, %2" : "=vr"(name) : "vr"(lhs), "vr"(rhs))
  // NLC intrinsic: nlc::mul(r, c6, remaining)
  SIGMOID_MUL(mul_p5, r, c6);
  // NLC intrinsic: nlc::add(c5, mul_p5, remaining)
  SIGMOID_ADD(p5, c5, mul_p5);
  // NLC intrinsic: nlc::mul(r, p5, remaining)
  SIGMOID_MUL(mul_p4, r, p5);
  // NLC intrinsic: nlc::add(c4, mul_p4, remaining)
  SIGMOID_ADD(p4, c4, mul_p4);
  // NLC intrinsic: nlc::mul(r, p4, remaining)
  SIGMOID_MUL(mul_p3, r, p4);
  // NLC intrinsic: nlc::add(c3, mul_p3, remaining)
  SIGMOID_ADD(p3, c3, mul_p3);
  // NLC intrinsic: nlc::mul(r, p3, remaining)
  SIGMOID_MUL(mul_p2, r, p3);
  // NLC intrinsic: nlc::add(c2, mul_p2, remaining)
  SIGMOID_ADD(p2, c2, mul_p2);
  // NLC intrinsic: nlc::mul(r, p2, remaining)
  SIGMOID_MUL(mul_p1, r, p2);
  // NLC intrinsic: nlc::add(one, mul_p1, remaining)
  SIGMOID_ADD(p1, one, mul_p1);
  // NLC intrinsic: nlc::mul(r, p1, remaining)
  SIGMOID_MUL(mul_tail, r, p1);
  // NLC intrinsic: nlc::add(one, mul_tail, remaining)
  SIGMOID_ADD(tail, one, mul_tail);
  // NLC intrinsic: nlc::mul(scale, tail, remaining)
  SIGMOID_MUL(result, scale, tail);
#undef SIGMOID_ADD
#undef SIGMOID_MUL
  return result;
}

bool chunk_has_nonfinite(const float* x, std::size_t active) noexcept {
  for (std::size_t lane = 0; lane < active; ++lane) {
    if (!std::isfinite(x[lane])) return true;
  }
  return false;
}

}  // namespace

float sigmoid_scalar_inline_asm(float x) noexcept {
  if (std::isnan(x)) return std::numeric_limits<float>::quiet_NaN();
  if (x == std::numeric_limits<float>::infinity()) return 1.0f;
  if (x == -std::numeric_limits<float>::infinity()) return 0.0f;
  if (x >= 0.0f) {
    const float e = exp_approx_scalar(0.0f - x);
    return 1.0f / (1.0f + e);
  }
  const float e = exp_approx_scalar(x);
  return e / (1.0f + e);
}

void sigmoid_inline_asm(const float* x, float* y, std::size_t n) noexcept {
  constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;
  constexpr std::size_t pf_iters = SigmoidInlineAsmConfig::kPrefetchIters;
  for (std::size_t i = 0; i < n; i += lanes) {
    const std::size_t remaining = n - i;
    const std::size_t pf_i = i + lanes * pf_iters;
    if (pf_i < n) {
      __builtin_prefetch(x + pf_i, 0, 3);
      __builtin_prefetch(y + pf_i, 1, 3);
    }
    const std::size_t active = remaining < lanes ? remaining : lanes;
    if (chunk_has_nonfinite(x + i, active)) {
      for (std::size_t lane = 0; lane < active; ++lane) {
        const std::size_t index = i + lane;
        y[index] = sigmoid_scalar_inline_asm(x[index]);
      }
      continue;
    }
    // NLC intrinsic: const nlc::vreg<float> x_v = nlc::load_vreg(x + i, remaining);
    asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
    nlc::vreg<float> x_v;
    asm volatile("vle32.v %0, (%1)" : "=vr"(x_v) : "r"(x + i));
    // NLC intrinsic: const nlc::vreg<float> zero = nlc::broadcast(0.0f);
    asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
    nlc::vreg<float> zero;
    asm volatile("vfmv.v.f %0, %1" : "=vr"(zero) : "f"(0.0f));
    // NLC intrinsic: const nlc::vreg<float> neg_x = nlc::sub(zero, x_v, remaining);
    asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
    nlc::vreg<float> neg_x;
    asm volatile("vfsub.vv %0, %1, %2" : "=vr"(neg_x) : "vr"(zero), "vr"(x_v));
    const nlc::vreg<float> e = exp_vector_inline_asm(neg_x, remaining);
    // NLC intrinsic: const nlc::vreg<float> one = nlc::broadcast(1.0f);
    asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
    nlc::vreg<float> one;
    asm volatile("vfmv.v.f %0, %1" : "=vr"(one) : "f"(1.0f));
    // NLC intrinsic: const nlc::vreg<float> denominator = nlc::add(one, e, remaining);
    asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
    nlc::vreg<float> denominator;
    asm volatile("vfadd.vv %0, %1, %2" : "=vr"(denominator) : "vr"(one), "vr"(e));
    // NLC intrinsic: const nlc::vreg<float> result = nlc::div(one, denominator, remaining);
    asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
    nlc::vreg<float> result;
    asm volatile("vfdiv.vv %0, %1, %2" : "=vr"(result) : "vr"(one), "vr"(denominator));
    // NLC intrinsic: nlc::store_vreg(y + i, result, remaining);
    asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
    asm volatile("vse32.v %0, (%1)" : : "vr"(result), "r"(y + i) : "memory");
  }
}

}  // namespace example::sigmoid
