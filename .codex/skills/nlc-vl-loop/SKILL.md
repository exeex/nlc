---
name: nlc-vl-loop
description: Rewrite UNIT.linear.hpp/.cpp loops into UNIT.vl.hpp/.cpp fixed-lane vector C++ IR. Use when Codex must transform scalar loops into vreg-traits lanes-stepped loops, compute remaining element counts for tail-aware intrinsic lowering, and preserve n modulo lanes tails without using inline asm or exposing vsetvl.
---

# NLC VL Loop

## Input

Start from `<unit>.linear.hpp` and optional `<unit>.linear.cpp` when available, otherwise from `<unit>.ref.hpp/.cpp`. Read `<unit>.idea.md` for target constraints.

## Output

Produce `<unit>.vl.hpp` plus `<unit>.vl.cpp` when needed. It should still be C++ and should not contain inline asm.

## Loop Form

Prefer this canonical structure for one-dimensional vectorized loops:

```cpp
constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;
for (std::size_t i = 0; i < n; i += lanes) {
    std::size_t remaining = n - i;
    bool tail = remaining < lanes;
    // Vector-width work for elements [i, i + min(remaining, lanes)).
}
```

Do not expose `vsetvl` in VL-stage output. The intrinsic lowering stage is responsible for selecting full-vector overloads or tail overloads that receive `remaining`.

Use `nlc::vreg_traits<T>::lanes` as the logical vector step. The current intrinsic policy keeps lane count fixed across supported scalar widths by mapping RVV shapes as `e8,m1`, `e16,m2`, `e32,m4`, and `e64,m8`. If the intrinsic layer is unavailable, use a local `lanes_for<T>()` placeholder and leave a clear lowering note.

## Tail Handling

- Never assume `n % vl == 0`.
- Compute `remaining = n - i` inside the loop.
- Ensure every operation that may touch inactive lanes can be lowered to a tail-aware intrinsic overload with `remaining`.
- Full iterations should lower to two-argument intrinsics, while tail iterations should lower to three-argument intrinsics such as `nlc::add(a, b, remaining)`.
- Preserve scalar fallback behavior for `n == 0`.
- For nested loops, identify which dimension is vectorized and keep other loop indexes scalar unless `<unit>.idea.md` asks otherwise.

## Restrictions

- Do not add prefetches; that is `nlc-prefetch-pipeline`.
- Do not replace operations with final NLC intrinsics.
- Do not emit `vsetvl` placeholders.
- Do not use inline asm.
- Do not overwrite `.linear` or `.ref` files.

## Completion Check

- Original `index++` or fixed-step scalar loops are rewritten to `index += nlc::vreg_traits<T>::lanes` or an equivalent local placeholder where vectorized.
- Tail elements are covered exactly once.
- No element beyond the logical bound is accessed.
