---
name: nlc-linearize-cpp
description: Rewrite UNIT.ref.hpp/.cpp scalar C++ into UNIT.linear.hpp/.cpp one-operation-per-line C++ IR for the NLC pipeline. Use when reference IR exists and Codex must expose each arithmetic, load, store, comparison, conversion, or call as a separate statement before vectorization or intrinsic lowering.
---

# NLC Linearize C++

## Input

Start from `<unit>.ref.hpp` and optional `<unit>.ref.cpp`. Read `<unit>.idea.md`.

## Output

Produce `<unit>.linear.hpp` plus `<unit>.linear.cpp` when needed. It remains valid C++ and must preserve scalar behavior.

Keep public signatures compatible with the `.ref` stage unless the idea contract explicitly requires a signature refinement. Rename includes from `.ref` to `.linear` only when appropriate for tests or wrappers.

## Rewrite Rules

- Split compound expressions so each statement performs one meaningful operation.
- Introduce named temporaries for intermediate values.
- Keep loads, arithmetic, comparisons, selects, calls, and stores on separate lines.
- Preserve original control flow unless a split is required to expose an operation.
- Do not introduce vector types, prefetches, intrinsics, inline asm, or `vl`.
- Do not overwrite `.ref` files; this is an IR-to-IR transform.
- Keep temporary names stable and descriptive enough for later lowering, such as `x2`, `term3`, `mask_in_range`, `y_next`.

## Examples

Rewrite:

```cpp
y[i] = a * x[i] + b;
```

as:

```cpp
auto x_i = x[i];
auto mul0 = a * x_i;
auto add0 = mul0 + b;
y[i] = add0;
```

Rewrite:

```cpp
if (x[i] < limit && y[i] != 0.0f) { ... }
```

as:

```cpp
auto x_i = x[i];
auto cmp0 = x_i < limit;
auto y_i = y[i];
auto cmp1 = y_i != 0.0f;
auto pred0 = cmp0 && cmp1;
if (pred0) { ... }
```

## Completion Check

- Each nontrivial statement contains only one operation.
- Evaluation order is explicit where C++ order could matter.
- The code remains scalar C++.
