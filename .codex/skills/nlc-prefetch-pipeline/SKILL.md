---
name: nlc-prefetch-pipeline
description: Add software-pipeline prefetching to UNIT.vl.hpp/.cpp and produce UNIT.prefetch.hpp/.cpp C++ IR. Use after nlc-vl-loop when Codex must insert prefetch operations for future iterations while preserving vl tail correctness and scalar semantics.
---

# NLC Prefetch Pipeline

## Input

Start from `<unit>.vl.hpp` and optional `<unit>.vl.cpp`. Read `<unit>.idea.md`.

## Output

Produce `<unit>.prefetch.hpp` plus `<unit>.prefetch.cpp` when needed. It remains C++ without inline asm.

## Prefetch Policy

- Prefetch only addresses that may be legally formed.
- Keep prefetch distance explicit, for example `constexpr std::size_t kPrefetchIters = 2;`.
- Compute the future index from the current loop index and `nlc::vreg_traits<T>::lanes` or the local lanes placeholder introduced by the VL stage.
- Guard prefetches so tails do not form out-of-range addresses.
- Prefetch reads and writes separately when useful.

## Canonical Pattern

```cpp
constexpr std::size_t kPrefetchIters = 2;
constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;

for (std::size_t i = 0; i < n; i += lanes) {
    std::size_t remaining = n - i;

    std::size_t pf_i = i + lanes * kPrefetchIters;
    if (pf_i < n) {
        nlc_prefetch_read(ptr + pf_i);
    }

    // work for [i, i + min(remaining, lanes))
}
```

Keep `remaining` available for downstream tail-aware intrinsic overloads. Do not introduce explicit `vsetvl`; the RVV backend owns `vsetvli` insertion.

## Restrictions

- Do not change algorithmic results.
- Do not prefetch through null or invalid optional pointers.
- Do not lower arithmetic to target intrinsics here except prefetch placeholders.
- Do not use inline asm.

## Completion Check

- Prefetches are advisory and removable without changing semantics.
- Tail handling from `<unit>.vl.hpp/.cpp` is still correct.
- Prefetch insertion does not hide or combine operations needed by intrinsic lowering.
