#include "exp.inline_asm.hpp"

#include "intrinsics/include/nlc_intrinsics_rvv.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace example::exp {
namespace {

constexpr float kLn2 = 0.69314718055994530942f;
constexpr float kInvLn2 = 1.44269504088896340736f;

float bit_cast_u32_to_f32_inline_asm(std::uint32_t bits) noexcept {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

float exp2_integer_scale_inline_asm(int k) noexcept {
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
  const float scale = bit_cast_u32_to_f32_inline_asm(exponent);
  return scale;
}

nlc::vreg<float> exp_tail_poly_inline_asm(nlc::vreg<float> r) noexcept {
  constexpr float c6 = 1.0f / 720.0f;
  constexpr float c5 = 1.0f / 120.0f;
  constexpr float c4 = 1.0f / 24.0f;
  constexpr float c3 = 1.0f / 6.0f;
  constexpr float c2 = 1.0f / 2.0f;

  // NLC intrinsic: const nlc::vreg<float> c6_v = nlc::broadcast(c6);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> c6_v;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(c6_v) : "f"(c6));
  // NLC intrinsic: const nlc::vreg<float> c5_v = nlc::broadcast(c5);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> c5_v;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(c5_v) : "f"(c5));
  // NLC intrinsic: const nlc::vreg<float> c4_v = nlc::broadcast(c4);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> c4_v;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(c4_v) : "f"(c4));
  // NLC intrinsic: const nlc::vreg<float> c3_v = nlc::broadcast(c3);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> c3_v;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(c3_v) : "f"(c3));
  // NLC intrinsic: const nlc::vreg<float> c2_v = nlc::broadcast(c2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> c2_v;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(c2_v) : "f"(c2));
  // NLC intrinsic: const nlc::vreg<float> c1_v = nlc::broadcast(1.0f);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> c1_v;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(c1_v) : "f"(1.0f));

  // NLC intrinsic: const nlc::vreg<float> mul_c6 = nlc::mul(r, c6_v);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> mul_c6;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(mul_c6) : "vr"(r), "vr"(c6_v));
  // NLC intrinsic: const nlc::vreg<float> add_c5 = nlc::add(c5_v, mul_c6);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> add_c5;
  asm volatile("vfadd.vv %0, %1, %2" : "=vr"(add_c5) : "vr"(c5_v), "vr"(mul_c6));
  // NLC intrinsic: const nlc::vreg<float> mul_c5 = nlc::mul(r, add_c5);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> mul_c5;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(mul_c5) : "vr"(r), "vr"(add_c5));
  // NLC intrinsic: const nlc::vreg<float> add_c4 = nlc::add(c4_v, mul_c5);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> add_c4;
  asm volatile("vfadd.vv %0, %1, %2" : "=vr"(add_c4) : "vr"(c4_v), "vr"(mul_c5));
  // NLC intrinsic: const nlc::vreg<float> mul_c4 = nlc::mul(r, add_c4);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> mul_c4;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(mul_c4) : "vr"(r), "vr"(add_c4));
  // NLC intrinsic: const nlc::vreg<float> add_c3 = nlc::add(c3_v, mul_c4);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> add_c3;
  asm volatile("vfadd.vv %0, %1, %2" : "=vr"(add_c3) : "vr"(c3_v), "vr"(mul_c4));
  // NLC intrinsic: const nlc::vreg<float> mul_c3 = nlc::mul(r, add_c3);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> mul_c3;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(mul_c3) : "vr"(r), "vr"(add_c3));
  // NLC intrinsic: const nlc::vreg<float> add_c2 = nlc::add(c2_v, mul_c3);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> add_c2;
  asm volatile("vfadd.vv %0, %1, %2" : "=vr"(add_c2) : "vr"(c2_v), "vr"(mul_c3));
  // NLC intrinsic: const nlc::vreg<float> mul_c2 = nlc::mul(r, add_c2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> mul_c2;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(mul_c2) : "vr"(r), "vr"(add_c2));
  // NLC intrinsic: const nlc::vreg<float> add_c1 = nlc::add(c1_v, mul_c2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> add_c1;
  asm volatile("vfadd.vv %0, %1, %2" : "=vr"(add_c1) : "vr"(c1_v), "vr"(mul_c2));
  // NLC intrinsic: const nlc::vreg<float> mul_c1 = nlc::mul(r, add_c1);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> mul_c1;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(mul_c1) : "vr"(r), "vr"(add_c1));
  // NLC intrinsic: const nlc::vreg<float> poly = nlc::add(c1_v, mul_c1);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> poly;
  asm volatile("vfadd.vv %0, %1, %2" : "=vr"(poly) : "vr"(c1_v), "vr"(mul_c1));
  return poly;
}

float exp_tail_poly_scalar_fallback_inline_asm(float r) noexcept {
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

nlc::vreg<float> exp_vector_inline_asm(nlc::vreg<float> x, std::size_t remaining) noexcept {
  // NLC intrinsic: const nlc::vreg<float> inv_ln2 = nlc::broadcast(kInvLn2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> inv_ln2;
  asm volatile("vfmv.v.f %0, %1" : "=vr"(inv_ln2) : "f"(kInvLn2));
  // NLC intrinsic: const nlc::vreg<float> scaled = nlc::mul(x, inv_ln2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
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
  // NLC intrinsic: const nlc::vreg<float> k_ln2 = nlc::mul(k_float, ln2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> k_ln2;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(k_ln2) : "vr"(k_float), "vr"(ln2));
  // NLC intrinsic: const nlc::vreg<float> r = nlc::sub(x, k_ln2);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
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
  const nlc::vreg<float> tail = exp_tail_poly_inline_asm(r);
  // NLC intrinsic: const nlc::vreg<float> result = nlc::mul(scale, tail);
  asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
  nlc::vreg<float> result;
  asm volatile("vfmul.vv %0, %1, %2" : "=vr"(result) : "vr"(scale), "vr"(tail));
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

float exp_scalar_inline_asm(float x) noexcept {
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

  const float scaled = x * kInvLn2;
  const int k = static_cast<int>(std::nearbyint(scaled));
  const float k_float = static_cast<float>(k);
  const float k_ln2 = k_float * kLn2;
  const float r = x - k_ln2;
  const float scale = exp2_integer_scale_inline_asm(k);
  const float tail = exp_tail_poly_scalar_fallback_inline_asm(r);
  const float result = scale * tail;
  return result;
}

void exp_inline_asm(const float* x, float* y, std::size_t n) noexcept {
  constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;
  constexpr std::size_t prefetch_iters = ExpInlineAsmConfig::kPrefetchIters;
  for (std::size_t i = 0; i < n; i += lanes) {
    const std::size_t remaining = n - i;
    const std::size_t pf_delta = lanes * prefetch_iters;
    const std::size_t pf_i = i + pf_delta;
    const bool has_prefetch = pf_i < n;
    if (has_prefetch) {
      __builtin_prefetch(x + pf_i, 0, 3);
      __builtin_prefetch(y + pf_i, 1, 3);
    }

    const bool tail = remaining < lanes;
    const std::size_t active = tail ? remaining : lanes;

    if (chunk_has_nonfinite(x + i, active)) {
      for (std::size_t lane = 0; lane < active; ++lane) {
        const std::size_t index = i + lane;
        const float x_i = x[index];
        const float y_i = exp_scalar_inline_asm(x_i);
        y[index] = y_i;
      }
    } else {
      // NLC intrinsic: const nlc::vreg<float> x_v = nlc::load_vreg(x + i, remaining);
      asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
      nlc::vreg<float> x_v;
      asm volatile("vle32.v %0, (%1)" : "=vr"(x_v) : "r"(x + i));
      const nlc::vreg<float> y_v = exp_vector_inline_asm(x_v, remaining);
      // NLC intrinsic: nlc::store_vreg(y + i, y_v, remaining);
      asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
      asm volatile("vse32.v %0, (%1)" : : "vr"(y_v), "r"(y + i) : "memory");
    }
  }
}

}  // namespace example::exp
