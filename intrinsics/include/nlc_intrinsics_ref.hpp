#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <type_traits>

#ifndef VLEN
#define VLEN 512
#endif

static_assert(VLEN > 0, "VLEN must be positive");
static_assert((VLEN % 8) == 0, "VLEN is measured in bits and must be byte-aligned");

namespace nlc {

struct scalar_policy {};
struct rvv_policy {};

template <typename scalar_t>
struct vreg {
    using scalar_type = scalar_t;

    static_assert((VLEN / 8) > 0, "VLEN must be large enough to hold at least one lane");

    static constexpr std::size_t lanes = VLEN / 8;
    scalar_t data[lanes];
};

template <typename scalar_t>
struct vreg_traits {
    using scalar_type = scalar_t;
    using vector_t = vreg<scalar_t>;

    static constexpr std::size_t lanes = vreg<scalar_t>::lanes;
};

template <typename T>
struct is_vreg : std::false_type {};

template <typename scalar_t>
struct is_vreg<vreg<scalar_t>> : std::true_type {};

template <typename T>
concept vreg_concept = is_vreg<std::remove_cvref_t<T>>::value;

inline std::size_t vsetvl_e32m1_ref(std::size_t remaining) {
    return remaining;
}

inline std::size_t vsetvl_e32m1(std::size_t remaining) {
    return vsetvl_e32m1_ref(remaining);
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

template <vreg_concept V, class S>
    requires(!vreg_concept<S>)
inline V add_ref(V lhs, S rhs) {
    V output{};
    for (std::size_t i = 0; i < V::lanes; ++i) {
        output.data[i] = lhs.data[i] + static_cast<typename V::scalar_type>(rhs);
    }
    return output;
}

template <vreg_concept V, class S>
    requires(!vreg_concept<S>)
inline V add_ref(V lhs, S rhs, std::size_t remaining) {
    (void)remaining;
    return add_ref(lhs, rhs);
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

template <vreg_concept T>
inline T sub_ref(T lhs, T rhs) {
    T output{};
    for (std::size_t i = 0; i < T::lanes; ++i) {
        output.data[i] = lhs.data[i] - rhs.data[i];
    }
    return output;
}

template <class T>
inline T sub_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return sub_ref(lhs, rhs);
}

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

template <vreg_concept T>
inline T mul_ref(T lhs, T rhs) {
    T output{};
    for (std::size_t i = 0; i < T::lanes; ++i) {
        output.data[i] = lhs.data[i] * rhs.data[i];
    }
    return output;
}

template <class T>
inline T mul_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return mul_ref(lhs, rhs);
}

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

template <vreg_concept T>
inline T div_ref(T lhs, T rhs) {
    T output{};
    for (std::size_t i = 0; i < T::lanes; ++i) {
        output.data[i] = lhs.data[i] / rhs.data[i];
    }
    return output;
}

template <class T>
inline T div_ref(T lhs, T rhs, std::size_t remaining) {
    (void)remaining;
    return div_ref(lhs, rhs);
}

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
inline vreg<T> load_vreg(const T* ptr, std::size_t remaining) {
    return load_vreg_ref(ptr, remaining);
}

template <class T>
inline void store_vreg_ref(T* ptr, vreg<T> value, std::size_t remaining) {
    const std::size_t active = remaining < vreg<T>::lanes ? remaining : vreg<T>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        ptr[i] = value.data[i];
    }
}

template <class T>
inline void store_vreg(T* ptr, vreg<T> value, std::size_t remaining) {
    store_vreg_ref(ptr, value, remaining);
}

template <class T>
inline vreg<T> broadcast_ref(T value) {
    vreg<T> output{};
    for (std::size_t i = 0; i < vreg<T>::lanes; ++i) {
        output.data[i] = value;
    }
    return output;
}

template <class T>
inline vreg<T> broadcast(T value) {
    return broadcast_ref(value);
}

inline vreg<std::int32_t> round_to_i32_nearest_ref(vreg<float> value, std::size_t remaining) {
    vreg<std::int32_t> output{};
    const std::size_t active = remaining < vreg<float>::lanes ? remaining : vreg<float>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        output.data[i] = static_cast<std::int32_t>(std::nearbyint(value.data[i]));
    }
    return output;
}

inline vreg<std::int32_t> round_to_i32_nearest(vreg<float> value, std::size_t remaining) {
    return round_to_i32_nearest_ref(value, remaining);
}

inline vreg<float> convert_i32_to_f32_ref(vreg<std::int32_t> value, std::size_t remaining) {
    vreg<float> output{};
    const std::size_t active = remaining < vreg<std::int32_t>::lanes ? remaining : vreg<std::int32_t>::lanes;
    for (std::size_t i = 0; i < active; ++i) {
        output.data[i] = static_cast<float>(value.data[i]);
    }
    return output;
}

inline vreg<float> convert_i32_to_f32(vreg<std::int32_t> value, std::size_t remaining) {
    return convert_i32_to_f32_ref(value, remaining);
}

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
Tile mma(Tile a, Tile b) {
    return mma_ref(a, b);
}

}  // namespace nlc
