#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <type_traits>

#if defined(__riscv) && defined(__riscv_vector)
#include <riscv_vector.h>
#endif

#ifndef VLEN
#define VLEN 512
#endif

#if defined(__GNUC__) || defined(__clang__)
#define NLC_ALWAYS_INLINE inline __attribute__((always_inline))
#else
#define NLC_ALWAYS_INLINE inline
#endif

static_assert(VLEN > 0, "VLEN must be positive");
static_assert((VLEN % 8) == 0, "VLEN is measured in bits and must be byte-aligned");

namespace nlc {

struct scalar_policy {};
struct rvv_policy {};

template <typename scalar_t>
struct vreg_traits;

#if defined(__riscv) && defined(__riscv_vector)
template <>
struct vreg_traits<float> {
    using scalar_type = float;
    using vector_t = vfloat32m4_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<double> {
    using scalar_type = double;
    using vector_t = vfloat64m8_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::int8_t> {
    using scalar_type = std::int8_t;
    using vector_t = vint8m1_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::uint8_t> {
    using scalar_type = std::uint8_t;
    using vector_t = vuint8m1_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::int16_t> {
    using scalar_type = std::int16_t;
    using vector_t = vint16m2_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::uint16_t> {
    using scalar_type = std::uint16_t;
    using vector_t = vuint16m2_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::int32_t> {
    using scalar_type = std::int32_t;
    using vector_t = vint32m4_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::uint32_t> {
    using scalar_type = std::uint32_t;
    using vector_t = vuint32m4_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::int64_t> {
    using scalar_type = std::int64_t;
    using vector_t = vint64m8_t;
    static constexpr std::size_t lanes = VLEN / 8;
};

template <>
struct vreg_traits<std::uint64_t> {
    using scalar_type = std::uint64_t;
    using vector_t = vuint64m8_t;
    static constexpr std::size_t lanes = VLEN / 8;
};
#else
template <typename scalar_t>
struct vreg_traits {
    using scalar_type = scalar_t;
    using vector_t = scalar_t[VLEN / 8];
    static constexpr std::size_t lanes = VLEN / 8;
};
#endif

template <typename T>
struct is_vreg : std::false_type {};

#if defined(__riscv) && defined(__riscv_vector)
template <typename scalar_t>
using vreg = typename vreg_traits<scalar_t>::vector_t;

template <>
struct is_vreg<vfloat32m4_t> : std::true_type {};

template <>
struct is_vreg<vfloat64m8_t> : std::true_type {};

template <>
struct is_vreg<vint8m1_t> : std::true_type {};

template <>
struct is_vreg<vuint8m1_t> : std::true_type {};

template <>
struct is_vreg<vint16m2_t> : std::true_type {};

template <>
struct is_vreg<vuint16m2_t> : std::true_type {};

template <>
struct is_vreg<vint32m4_t> : std::true_type {};

template <>
struct is_vreg<vuint32m4_t> : std::true_type {};

template <>
struct is_vreg<vint64m8_t> : std::true_type {};

template <>
struct is_vreg<vuint64m8_t> : std::true_type {};
#else
template <typename scalar_t>
struct vreg {
    using scalar_type = scalar_t;
    using native_type = typename vreg_traits<scalar_t>::vector_t;

    static_assert((VLEN / 8) >= sizeof(scalar_t),
                  "VLEN must be large enough to hold at least one scalar lane");

    static constexpr std::size_t lanes = vreg_traits<scalar_t>::lanes;
    native_type data;
};

template <typename scalar_t>
struct is_vreg<vreg<scalar_t>> : std::true_type {};
#endif

template <typename T>
concept vreg_concept = is_vreg<std::remove_cvref_t<T>>::value;

template <typename T>
struct vreg_scalar;

#if defined(__riscv) && defined(__riscv_vector)
template <>
struct vreg_scalar<vfloat32m4_t> {
    using type = float;
};

template <>
struct vreg_scalar<vfloat64m8_t> {
    using type = double;
};

template <>
struct vreg_scalar<vint8m1_t> {
    using type = std::int8_t;
};

template <>
struct vreg_scalar<vuint8m1_t> {
    using type = std::uint8_t;
};

template <>
struct vreg_scalar<vint16m2_t> {
    using type = std::int16_t;
};

template <>
struct vreg_scalar<vuint16m2_t> {
    using type = std::uint16_t;
};

template <>
struct vreg_scalar<vint32m4_t> {
    using type = std::int32_t;
};

template <>
struct vreg_scalar<vuint32m4_t> {
    using type = std::uint32_t;
};

template <>
struct vreg_scalar<vint64m8_t> {
    using type = std::int64_t;
};

template <>
struct vreg_scalar<vuint64m8_t> {
    using type = std::uint64_t;
};
#else
template <typename scalar_t>
struct vreg_scalar<vreg<scalar_t>> {
    using type = scalar_t;
};
#endif

template <typename T>
using vreg_scalar_t = typename vreg_scalar<std::remove_cvref_t<T>>::type;

NLC_ALWAYS_INLINE std::size_t vsetvl_ref(std::size_t remaining) {
    return remaining;
}

NLC_ALWAYS_INLINE std::size_t vsetvl_e8m1_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    std::size_t vl;
    asm volatile("vsetvli %0, %1, e8, m1, ta, ma"
                 : "=r"(vl)
                 : "r"(remaining));
    return vl;
#else
    return vsetvl_ref(remaining);
#endif
}

NLC_ALWAYS_INLINE std::size_t vsetvl_e16m2_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    std::size_t vl;
    asm volatile("vsetvli %0, %1, e16, m2, ta, ma"
                 : "=r"(vl)
                 : "r"(remaining));
    return vl;
#else
    return vsetvl_ref(remaining);
#endif
}

NLC_ALWAYS_INLINE std::size_t vsetvl_e32m4_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    std::size_t vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma"
                 : "=r"(vl)
                 : "r"(remaining));
    return vl;
#else
    return vsetvl_ref(remaining);
#endif
}

NLC_ALWAYS_INLINE std::size_t vsetvl_e64m8_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    std::size_t vl;
    asm volatile("vsetvli %0, %1, e64, m8, ta, ma"
                 : "=r"(vl)
                 : "r"(remaining));
    return vl;
#else
    return vsetvl_ref(remaining);
#endif
}

NLC_ALWAYS_INLINE void setvlmax_e8m1_hw() {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, zero, e8, m1, ta, ma");
#endif
}

NLC_ALWAYS_INLINE void setvlmax_e16m2_hw() {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, zero, e16, m2, ta, ma");
#endif
}

NLC_ALWAYS_INLINE void setvlmax_e32m4_hw() {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
#endif
}

NLC_ALWAYS_INLINE void setvlmax_e64m8_hw() {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, zero, e64, m8, ta, ma");
#endif
}

NLC_ALWAYS_INLINE void setvl_e8m1_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, %0, e8, m1, ta, ma" : : "r"(remaining));
#else
    (void)remaining;
#endif
}

NLC_ALWAYS_INLINE void setvl_e16m2_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, %0, e16, m2, ta, ma" : : "r"(remaining));
#else
    (void)remaining;
#endif
}

NLC_ALWAYS_INLINE void setvl_e32m4_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
#else
    (void)remaining;
#endif
}

NLC_ALWAYS_INLINE void setvl_e64m8_hw(std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    asm volatile("vsetvli zero, %0, e64, m8, ta, ma" : : "r"(remaining));
#else
    (void)remaining;
#endif
}

template <typename scalar_t>
NLC_ALWAYS_INLINE void setvlmax_hw();

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::int8_t>() {
    setvlmax_e8m1_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::uint8_t>() {
    setvlmax_e8m1_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::int16_t>() {
    setvlmax_e16m2_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::uint16_t>() {
    setvlmax_e16m2_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::int32_t>() {
    setvlmax_e32m4_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::uint32_t>() {
    setvlmax_e32m4_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<float>() {
    setvlmax_e32m4_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::int64_t>() {
    setvlmax_e64m8_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<std::uint64_t>() {
    setvlmax_e64m8_hw();
}

template <>
NLC_ALWAYS_INLINE void setvlmax_hw<double>() {
    setvlmax_e64m8_hw();
}

template <typename scalar_t>
NLC_ALWAYS_INLINE void setvl_hw(std::size_t remaining);

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::int8_t>(std::size_t remaining) {
    setvl_e8m1_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::uint8_t>(std::size_t remaining) {
    setvl_e8m1_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::int16_t>(std::size_t remaining) {
    setvl_e16m2_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::uint16_t>(std::size_t remaining) {
    setvl_e16m2_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::int32_t>(std::size_t remaining) {
    setvl_e32m4_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::uint32_t>(std::size_t remaining) {
    setvl_e32m4_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<float>(std::size_t remaining) {
    setvl_e32m4_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::int64_t>(std::size_t remaining) {
    setvl_e64m8_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<std::uint64_t>(std::size_t remaining) {
    setvl_e64m8_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE void setvl_hw<double>(std::size_t remaining) {
    setvl_e64m8_hw(remaining);
}

template <typename scalar_t>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw(std::size_t remaining);

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::int8_t>(std::size_t remaining) {
    return vsetvl_e8m1_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::uint8_t>(std::size_t remaining) {
    return vsetvl_e8m1_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::int16_t>(std::size_t remaining) {
    return vsetvl_e16m2_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::uint16_t>(std::size_t remaining) {
    return vsetvl_e16m2_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::int32_t>(std::size_t remaining) {
    return vsetvl_e32m4_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::uint32_t>(std::size_t remaining) {
    return vsetvl_e32m4_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<float>(std::size_t remaining) {
    return vsetvl_e32m4_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::int64_t>(std::size_t remaining) {
    return vsetvl_e64m8_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<std::uint64_t>(std::size_t remaining) {
    return vsetvl_e64m8_hw(remaining);
}

template <>
NLC_ALWAYS_INLINE std::size_t vsetvl_hw<double>(std::size_t remaining) {
    return vsetvl_e64m8_hw(remaining);
}

NLC_ALWAYS_INLINE std::size_t vsetvl_e32m1_ref(std::size_t remaining) {
    return vsetvl_ref(remaining);
}

NLC_ALWAYS_INLINE std::size_t vsetvl_e32m1_hw(std::size_t remaining) {
    return vsetvl_e32m4_hw(remaining);
}

NLC_ALWAYS_INLINE std::size_t vsetvl_e32m1(std::size_t remaining) {
    return vsetvl_e32m1_hw(remaining);
}

template <class T>
inline T load_ref(const T* ptr) {
    return *ptr;
}

template <class T>
inline T load(const T* ptr) {
    return load_ref(ptr);
}

template <class T>
inline void store_ref(T* ptr, T value) {
    *ptr = value;
}

template <class T>
inline void store(T* ptr, T value) {
    store_ref(ptr, value);
}

template <class T>
    requires(!vreg_concept<T>)
inline T add_ref(T lhs, T rhs) {
    return lhs + rhs;
}

template <class T>
    requires(!vreg_concept<T>)
inline T add_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return add_ref(lhs, rhs);
}

#if defined(__riscv) && defined(__riscv_vector)
inline vreg<float> add_ref(vreg<float> lhs, vreg<float> rhs) {
    setvlmax_hw<float>();
    vreg<float> output;
    asm volatile("vfadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<float> add_ref(vreg<float> lhs, vreg<float> rhs, std::size_t remaining) {
    setvl_hw<float>(remaining);
    vreg<float> output;
    asm volatile("vfadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<double> add_ref(vreg<double> lhs, vreg<double> rhs) {
    setvlmax_hw<double>();
    vreg<double> output;
    asm volatile("vfadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<double> add_ref(vreg<double> lhs, vreg<double> rhs, std::size_t remaining) {
    setvl_hw<double>(remaining);
    vreg<double> output;
    asm volatile("vfadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int8_t> add_ref(vreg<std::int8_t> lhs, vreg<std::int8_t> rhs) {
    setvlmax_hw<std::int8_t>();
    vreg<std::int8_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int8_t> add_ref(vreg<std::int8_t> lhs, vreg<std::int8_t> rhs, std::size_t remaining) {
    setvl_hw<std::int8_t>(remaining);
    vreg<std::int8_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint8_t> add_ref(vreg<std::uint8_t> lhs, vreg<std::uint8_t> rhs) {
    setvlmax_hw<std::uint8_t>();
    vreg<std::uint8_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint8_t> add_ref(vreg<std::uint8_t> lhs, vreg<std::uint8_t> rhs, std::size_t remaining) {
    setvl_hw<std::uint8_t>(remaining);
    vreg<std::uint8_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int16_t> add_ref(vreg<std::int16_t> lhs, vreg<std::int16_t> rhs) {
    setvlmax_hw<std::int16_t>();
    vreg<std::int16_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int16_t> add_ref(vreg<std::int16_t> lhs, vreg<std::int16_t> rhs, std::size_t remaining) {
    setvl_hw<std::int16_t>(remaining);
    vreg<std::int16_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint16_t> add_ref(vreg<std::uint16_t> lhs, vreg<std::uint16_t> rhs) {
    setvlmax_hw<std::uint16_t>();
    vreg<std::uint16_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint16_t> add_ref(vreg<std::uint16_t> lhs, vreg<std::uint16_t> rhs, std::size_t remaining) {
    setvl_hw<std::uint16_t>(remaining);
    vreg<std::uint16_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int32_t> add_ref(vreg<std::int32_t> lhs, vreg<std::int32_t> rhs) {
    setvlmax_hw<std::int32_t>();
    vreg<std::int32_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int32_t> add_ref(vreg<std::int32_t> lhs, vreg<std::int32_t> rhs, std::size_t remaining) {
    setvl_hw<std::int32_t>(remaining);
    vreg<std::int32_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint32_t> add_ref(vreg<std::uint32_t> lhs, vreg<std::uint32_t> rhs) {
    setvlmax_hw<std::uint32_t>();
    vreg<std::uint32_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint32_t> add_ref(vreg<std::uint32_t> lhs, vreg<std::uint32_t> rhs, std::size_t remaining) {
    setvl_hw<std::uint32_t>(remaining);
    vreg<std::uint32_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int64_t> add_ref(vreg<std::int64_t> lhs, vreg<std::int64_t> rhs) {
    setvlmax_hw<std::int64_t>();
    vreg<std::int64_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::int64_t> add_ref(vreg<std::int64_t> lhs, vreg<std::int64_t> rhs, std::size_t remaining) {
    setvl_hw<std::int64_t>(remaining);
    vreg<std::int64_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint64_t> add_ref(vreg<std::uint64_t> lhs, vreg<std::uint64_t> rhs) {
    setvlmax_hw<std::uint64_t>();
    vreg<std::uint64_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<std::uint64_t> add_ref(vreg<std::uint64_t> lhs, vreg<std::uint64_t> rhs, std::size_t remaining) {
    setvl_hw<std::uint64_t>(remaining);
    vreg<std::uint64_t> output;
    asm volatile("vadd.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}
#else
template <vreg_concept T>
inline T add_ref(T lhs, T rhs) {
    T output{};
    for (std::size_t i = 0; i < T::lanes; ++i) {
        output.data[i] = lhs.data[i] + rhs.data[i];
    }
    return output;
}

template <vreg_concept T>
inline T add_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return add_ref(lhs, rhs);
}
#endif

template <vreg_concept V, class S>
    requires(!vreg_concept<S>)
inline V add_ref(V lhs, S rhs) {
#if defined(__riscv) && defined(__riscv_vector)
    using scalar_t = vreg_scalar_t<V>;
    setvlmax_hw<scalar_t>();
    V output;
    if constexpr (std::same_as<scalar_t, float>) {
        asm volatile("vfadd.vf %0, %1, %2"
                     : "=vr"(output)
                     : "vr"(lhs), "f"(static_cast<scalar_t>(rhs)));
    } else {
        asm volatile("vadd.vx %0, %1, %2"
                     : "=vr"(output)
                     : "vr"(lhs), "r"(static_cast<scalar_t>(rhs)));
    }
    return output;
#else
    V output{};
    for (std::size_t i = 0; i < V::lanes; ++i) {
        output.data[i] = lhs.data[i] + static_cast<typename V::scalar_type>(rhs);
    }
    return output;
#endif
}

template <vreg_concept V, class S>
    requires(!vreg_concept<S>)
inline V add_ref(V lhs, S rhs, std::size_t remaining) {
#if defined(__riscv) && defined(__riscv_vector)
    using scalar_t = vreg_scalar_t<V>;
    setvl_hw<scalar_t>(remaining);
    V output;
    if constexpr (std::same_as<scalar_t, float>) {
        asm volatile("vfadd.vf %0, %1, %2"
                     : "=vr"(output)
                     : "vr"(lhs), "f"(static_cast<scalar_t>(rhs)));
    } else {
        asm volatile("vadd.vx %0, %1, %2"
                     : "=vr"(output)
                     : "vr"(lhs), "r"(static_cast<scalar_t>(rhs)));
    }
    return output;
#else
    (void)remaining;
    return add_ref(lhs, rhs);
#endif
}

template <class T>
inline T add(T lhs, T rhs) {
    return add_ref(lhs, rhs);
}

template <vreg_concept V, class S>
    requires(!vreg_concept<S>)
inline V add(V lhs, S rhs) {
    return add_ref(lhs, rhs);
}

template <class T>
inline T add(T lhs, T rhs, std::size_t remaining) {
    return add_ref(lhs, rhs, remaining);
}

template <vreg_concept V, class S>
    requires(!vreg_concept<S>)
inline V add(V lhs, S rhs, std::size_t remaining) {
    return add_ref(lhs, rhs, remaining);
}

template <class T>
inline T sub_ref(T lhs, T rhs) {
    return lhs - rhs;
}

#if defined(__riscv) && defined(__riscv_vector)
inline vreg<float> sub_ref(vreg<float> lhs, vreg<float> rhs) {
    setvlmax_hw<float>();
    vreg<float> output;
    asm volatile("vfsub.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<float> sub_ref(vreg<float> lhs, vreg<float> rhs, std::size_t remaining) {
    setvl_hw<float>(remaining);
    vreg<float> output;
    asm volatile("vfsub.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}
#endif

#if !defined(__riscv) || !defined(__riscv_vector)
template <vreg_concept T>
inline T sub_ref(T lhs, T rhs) {
    T output{};
    for (std::size_t i = 0; i < T::lanes; ++i) {
        output.data[i] = lhs.data[i] - rhs.data[i];
    }
    return output;
}


template <vreg_concept T>
inline T sub_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return sub_ref(lhs, rhs);
}
#endif

template <class T>
inline T sub(T lhs, T rhs) {
    return sub_ref(lhs, rhs);
}

template <class T>
inline T sub(T lhs, T rhs, std::size_t remaining) {
    return sub_ref(lhs, rhs, remaining);
}

template <class T>
inline T mul_ref(T lhs, T rhs) {
    return lhs * rhs;
}

#if defined(__riscv) && defined(__riscv_vector)
inline vreg<float> mul_ref(vreg<float> lhs, vreg<float> rhs) {
    setvlmax_hw<float>();
    vreg<float> output;
    asm volatile("vfmul.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<float> mul_ref(vreg<float> lhs, vreg<float> rhs, std::size_t remaining) {
    setvl_hw<float>(remaining);
    vreg<float> output;
    asm volatile("vfmul.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}
#endif

#if !defined(__riscv) || !defined(__riscv_vector)
template <vreg_concept T>
inline T mul_ref(T lhs, T rhs) {
    T output{};
    for (std::size_t i = 0; i < T::lanes; ++i) {
        output.data[i] = lhs.data[i] * rhs.data[i];
    }
    return output;
}


template <vreg_concept T>
inline T mul_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return mul_ref(lhs, rhs);
}
#endif

template <class T>
inline T mul(T lhs, T rhs) {
    return mul_ref(lhs, rhs);
}

template <class T>
inline T mul(T lhs, T rhs, std::size_t remaining) {
    return mul_ref(lhs, rhs, remaining);
}

template <class T>
inline T div_ref(T lhs, T rhs) {
    return lhs / rhs;
}

#if defined(__riscv) && defined(__riscv_vector)
inline vreg<float> div_ref(vreg<float> lhs, vreg<float> rhs) {
    setvlmax_hw<float>();
    vreg<float> output;
    asm volatile("vfdiv.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}

inline vreg<float> div_ref(vreg<float> lhs, vreg<float> rhs,
                           std::size_t remaining) {
    setvl_hw<float>(remaining);
    vreg<float> output;
    asm volatile("vfdiv.vv %0, %1, %2"
                 : "=vr"(output)
                 : "vr"(lhs), "vr"(rhs));
    return output;
}
#else
template <vreg_concept T>
inline T div_ref(T lhs, T rhs) {
    T output{};
    for (std::size_t i = 0; i < T::lanes; ++i) {
        output.data[i] = lhs.data[i] / rhs.data[i];
    }
    return output;
}

template <vreg_concept T>
inline T div_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return div_ref(lhs, rhs);
}
#endif

template <class T>
inline T div(T lhs, T rhs) {
    return div_ref(lhs, rhs);
}

template <class T>
inline T div(T lhs, T rhs, std::size_t remaining) {
    return div_ref(lhs, rhs, remaining);
}

template <class T>
inline bool cmp_lt_ref(T lhs, T rhs) {
    return lhs < rhs;
}

template <class T>
inline bool cmp_lt(T lhs, T rhs) {
    return cmp_lt_ref(lhs, rhs);
}

template <class T>
inline bool cmp_ne_ref(T lhs, T rhs) {
    return lhs != rhs;
}

template <class T>
inline bool cmp_ne(T lhs, T rhs) {
    return cmp_ne_ref(lhs, rhs);
}

template <class T>
inline T select_ref(bool pred, T if_true, T if_false) {
    return pred ? if_true : if_false;
}

template <class T>
inline T select(bool pred, T if_true, T if_false) {
    return select_ref(pred, if_true, if_false);
}

inline void prefetch_read(const void* ptr) {
#if defined(__GNUC__) || defined(__clang__)
    __builtin_prefetch(ptr, 0, 3);
#else
    (void)ptr;
#endif
}

inline void prefetch_write(const void* ptr) {
#if defined(__GNUC__) || defined(__clang__)
    __builtin_prefetch(ptr, 1, 3);
#else
    (void)ptr;
#endif
}

#if defined(__riscv) && defined(__riscv_vector)
inline vreg<float> load_vreg_ref(const float* ptr, std::size_t remaining) {
    setvl_hw<float>(remaining);
    vreg<float> output;
    asm volatile("vle32.v %0, (%1)" : "=vr"(output) : "r"(ptr));
    return output;
}

inline void store_vreg_ref(float* ptr, vreg<float> value, std::size_t remaining) {
    setvl_hw<float>(remaining);
    asm volatile("vse32.v %0, (%1)" : : "vr"(value), "r"(ptr) : "memory");
}

inline vreg<float> broadcast_ref(float value) {
    setvlmax_hw<float>();
    vreg<float> output;
    asm volatile("vfmv.v.f %0, %1" : "=vr"(output) : "f"(value));
    return output;
}

inline vreg<std::int32_t> broadcast_ref(std::int32_t value) {
    setvlmax_hw<std::int32_t>();
    vreg<std::int32_t> output;
    asm volatile("vmv.v.x %0, %1" : "=vr"(output) : "r"(value));
    return output;
}

inline vreg<std::int32_t> round_to_i32_nearest_ref(vreg<float> value, std::size_t remaining) {
    setvl_hw<float>(remaining);
    vreg<std::int32_t> output;
    asm volatile("vfcvt.x.f.v %0, %1" : "=vr"(output) : "vr"(value));
    return output;
}
#else
template <class T>
inline vreg<T> load_vreg_ref(const T* ptr, std::size_t remaining) {
    vreg<T> output{};
    const std::size_t active = remaining < vreg<T>::lanes ? remaining : vreg<T>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        output.data[i] = ptr[i];
    }
    return output;
}

template <class T>
inline void store_vreg_ref(T* ptr, vreg<T> value, std::size_t remaining) {
    const std::size_t active = remaining < vreg<T>::lanes ? remaining : vreg<T>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        ptr[i] = value.data[i];
    }
}

template <class T>
inline vreg<T> broadcast_ref(T value) {
    vreg<T> output{};
    for (std::size_t i = 0; i < vreg<T>::lanes; ++i) {
        output.data[i] = value;
    }
    return output;
}

inline vreg<std::int32_t> round_to_i32_nearest_ref(vreg<float> value, std::size_t remaining) {
    vreg<std::int32_t> output{};
    const std::size_t active = remaining < vreg<float>::lanes ? remaining : vreg<float>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        output.data[i] = static_cast<std::int32_t>(std::nearbyint(value.data[i]));
    }
    return output;
}
#endif

template <class T>
inline vreg<T> load_vreg(const T* ptr, std::size_t remaining) {
    return load_vreg_ref(ptr, remaining);
}

template <class T>
inline void store_vreg(T* ptr, vreg<T> value, std::size_t remaining) {
    store_vreg_ref(ptr, value, remaining);
}

template <class T>
inline vreg<T> broadcast(T value) {
    return broadcast_ref(value);
}

inline vreg<std::int32_t> round_to_i32_nearest(vreg<float> value, std::size_t remaining) {
    return round_to_i32_nearest_ref(value, remaining);
}

#if defined(__riscv) && defined(__riscv_vector)
inline vreg<float> convert_i32_to_f32_ref(vreg<std::int32_t> value, std::size_t remaining) {
    setvl_hw<float>(remaining);
    vreg<float> output;
    asm volatile("vfcvt.f.x.v %0, %1" : "=vr"(output) : "vr"(value));
    return output;
}
#else
inline vreg<float> convert_i32_to_f32_ref(vreg<std::int32_t> value, std::size_t remaining) {
    vreg<float> output{};
    const std::size_t active = remaining < vreg<std::int32_t>::lanes ? remaining : vreg<std::int32_t>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        output.data[i] = static_cast<float>(value.data[i]);
    }
    return output;
}
#endif

inline vreg<float> convert_i32_to_f32(vreg<std::int32_t> value, std::size_t remaining) {
    return convert_i32_to_f32_ref(value, remaining);
}

#if defined(__riscv) && defined(__riscv_vector)
inline vreg<float> exp2_i32_to_f32_ref(vreg<std::int32_t> value, std::size_t remaining) {
    setvl_hw<std::int32_t>(remaining);
    const vreg<std::int32_t> biased = add(value, std::int32_t{127}, remaining);
    vreg<std::int32_t> exponent_bits;
    asm volatile("vsll.vi %0, %1, 23"
                 : "=vr"(exponent_bits)
                 : "vr"(biased));
    vreg<float> output;
    asm volatile("vmv.v.v %0, %1"
                 : "=vr"(output)
                 : "vr"(exponent_bits));
    return output;
}
#else
inline vreg<float> exp2_i32_to_f32_ref(vreg<std::int32_t> value, std::size_t remaining) {
    vreg<float> output{};
    const std::size_t active = remaining < vreg<std::int32_t>::lanes ? remaining : vreg<std::int32_t>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        const std::int32_t k = value.data[i];
        if (k > 127) {
            output.data[i] = __builtin_inff();
        } else if (k < -126) {
            output.data[i] = 0.0f;
        } else {
            const std::uint32_t bits = static_cast<std::uint32_t>(k + 127) << 23;
            float scale = 0.0f;
            __builtin_memcpy(&scale, &bits, sizeof(scale));
            output.data[i] = scale;
        }
    }
    return output;
}
#endif

inline vreg<float> exp2_i32_to_f32(vreg<std::int32_t> value, std::size_t remaining) {
    return exp2_i32_to_f32_ref(value, remaining);
}

template <class Tile>
Tile mma_ref(Tile a, Tile b) {
    Tile c{};
    for (std::size_t i = 0; i < Tile::rows; ++i) {
        for (std::size_t j = 0; j < Tile::cols; ++j) {
            for (std::size_t k = 0; k < Tile::inner; ++k) {
                c(i, j) += a(i, k) * b(k, j);
            }
        }
    }
    return c;
}

template <class Tile>
Tile mma_hw(Tile a, Tile b) {
    return mma_ref(a, b);
}

template <class Tile>
Tile mma(Tile a, Tile b) {
    return mma_hw(a, b);
}

}  // namespace nlc
