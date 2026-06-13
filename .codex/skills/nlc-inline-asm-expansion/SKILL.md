---
name: nlc-inline-asm-expansion
description: Expand NLC RVV intrinsic-stage C++ such as UNIT.intrinsic.cpp into UNIT.inline_asm.cpp by mechanically inlining wrappers from intrinsics/include/nlc_intrinsics_rvv.hpp. Use after nlc-intrinsic-lowering when Codex must expose RVV inline asm directly for LLM scheduling, vsetvl cleanup, asm freezing, or later real-hardware benchmarking.
---

# NLC Inline ASM Expansion

## Input

Start from `<unit>.intrinsic.hpp/.cpp`. Read:

- `<unit>.idea.md`
- `<unit>.intrinsic.hpp`
- `<unit>.intrinsic.cpp`
- `intrinsics/include/nlc_intrinsics.hpp`
- `intrinsics/include/nlc_intrinsics_rvv.hpp`

Do not use `<unit>.intrinsic.s` as the only source of truth. It is useful for inspection, but this stage should preserve the C++ function shape from `<unit>.intrinsic.cpp`.

## Output

Produce `<unit>.inline_asm.hpp`, `<unit>.inline_asm.cpp`, and `<unit>.inline_asm.s` when a public declaration is needed. Generate the `.s` from `<unit>.inline_asm.cpp` with `-O2`, mirroring the intrinsic-stage assembly artifact. For a unit under `example/exp/`, the expected output is:

```text
example/exp/exp.inline_asm.hpp
example/exp/exp.inline_asm.cpp
example/exp/exp.inline_asm.s
```

Keep earlier artifacts unchanged.

## Expansion Rules

- Replace calls to `nlc::` RVV intrinsics with their corresponding inline asm bodies from `nlc_intrinsics_rvv.hpp`.
- Preserve the surrounding C++ control flow, loop structure, function shape, constants, and tail handling from `<unit>.intrinsic.cpp`.
- Keep `asm volatile` constraints from the intrinsic wrapper, such as `"=vr"` and `"vr"` for vector registers.
- Do not manually allocate RVV registers. Let compiler constraints allocate vregs.
- Preserve `remaining` as an element count for tail `setvl` forms.
- Keep scalar fallback code only when required by the idea contract, such as special-value handling for `NaN` or infinities.
- Rename stage functions predictably, for example `exp_intrinsic` -> `exp_inline_asm` and `exp_scalar_intrinsic` -> `exp_scalar_inline_asm` when present.
- Include only standard headers and the generated stage header unless a local type declaration is required. Avoid depending on `nlc_intrinsics.hpp` after expansion except for shared type aliases that cannot reasonably be copied.
- Add comments that map each expanded asm block back to the original C intrinsic expression.

## Traceability Comments

Use comments to preserve the original intrinsic-stage source mapping. Prefer this form immediately before the replacement code:

```cpp
// NLC intrinsic: const nlc::vreg<float> mul_c6 = nlc::mul(r, c6_v);
asm volatile("vfmul.vv %0, %1, %2"
             : "=vr"(mul_c6)
             : "vr"(r), "vr"(c6_v));
```

For multi-instruction expansions, keep one comment for the original expression and optionally short comments for substeps:

```cpp
// NLC intrinsic: const nlc::vreg<float> scale = nlc::exp2_i32_to_f32(k, remaining);
//   k + exponent bias
asm volatile("vadd.vx %0, %1, %2" : "=vr"(biased) : "vr"(k), "r"(127));
//   shift biased exponent into f32 exponent bits
asm volatile("vsll.vi %0, %1, 23" : "=vr"(exponent_bits) : "vr"(biased));
```

Do not delete these traceability comments during this stage. Later optimization stages may update them, but should keep a way to relate optimized asm back to the original intrinsic expression.

## Mechanical Mapping

Use overload resolution from `nlc_intrinsics_rvv.hpp` to choose the asm form:

- `nlc::add(vreg<T>, vreg<T>)` lowers to `.vv` forms such as `vfadd.vv` or `vadd.vv`.
- `nlc::add(vreg<T>, scalar)` lowers to `.vf` or `.vx` forms such as `vfadd.vf` or `vadd.vx`.
- `nlc::mul(vreg<float>, vreg<float>)` lowers to `vfmul.vv`.
- `nlc::sub(vreg<float>, vreg<float>)` lowers to `vfsub.vv`.
- `nlc::round_to_i32_nearest(vreg<float>, remaining)` lowers to `vfcvt.x.f.v`.
- `nlc::convert_i32_to_f32(vreg<int32_t>, remaining)` lowers to `vfcvt.f.x.v`.
- `nlc::load_vreg(ptr, remaining)` lowers to `vle32.v`.
- `nlc::store_vreg(ptr, value, remaining)` lowers to `vse32.v`.
- `nlc::broadcast(float)` lowers to `vfmv.v.f`; `nlc::broadcast(int32_t)` lowers to `vmv.v.x`.

If an intrinsic wrapper uses `setvlmax_hw<T>()` or `setvl_hw<T>(remaining)`, inline that setup exactly in this stage. Do not eliminate redundant `vsetvli` here; leave that for a later vsetvl-elimination stage.

## Validation

Before finishing:

- Confirm `<unit>.inline_asm.cpp` no longer calls `nlc::add`, `nlc::mul`, `nlc::sub`, `nlc::load_vreg`, `nlc::store_vreg`, `nlc::round_to_*`, or `nlc::convert_*` in the expanded hot path.
- Confirm expanded hot-path asm blocks have `// NLC intrinsic:` comments that point back to the original `<unit>.intrinsic.cpp` expression.
- Compile for rv64/RVV:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> -c <unit-dir>/<unit>.inline_asm.cpp \
  -o /tmp/<unit>.inline_asm.rv64.o
```

- Generate `<unit>.inline_asm.s` for inspection with the same optimization level:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> -S <unit-dir>/<unit>.inline_asm.cpp \
  -o <unit-dir>/<unit>.inline_asm.s
```

Do not use `-O0` for the canonical `.inline_asm.s`; if an unoptimized comparison is needed, write it under a distinct name such as `<unit>.inline_asm.O0.s`.

- When a proof runner exists or can be created cheaply, compare the inline-asm stage against `<unit>.ref` under QEMU:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> \
  <unit-dir>/<unit>.ref.cpp <unit-dir>/<unit>.inline_asm.cpp \
  <unit-dir>/<unit>.rv64.proof.cpp \
  -o /tmp/<unit>.inline_asm.rv64.proof

qemu-riscv64 -L /usr/riscv64-linux-gnu /tmp/<unit>.inline_asm.rv64.proof
```

## Stop Conditions

Stop and report a precise diagnostic when:

- A required intrinsic wrapper is missing from `nlc_intrinsics_rvv.hpp`.
- The wrapper depends on backend-private state that cannot be represented in inline asm C++.
- The expanded code would need manual RVV register allocation.
- The rv64 compiler rejects the inline asm constraints.
