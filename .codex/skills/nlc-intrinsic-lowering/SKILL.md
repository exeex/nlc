---
name: nlc-intrinsic-lowering
description: Lower staged NLC C++ IR to UNIT.intrinsic.hpp/.cpp by replacing operations with calls in intrinsics/include/nlc_intrinsics.hpp. Use after linearization, vl-loop rewriting, or prefetch pipelining when Codex must replace internal operations with NLC intrinsic calls that provide both reference semantics and hardware/inline-asm lowering hooks.
---

# NLC Intrinsic Lowering

## Input

Start from `<unit>.prefetch.hpp/.cpp` when available, otherwise from `<unit>.vl.hpp/.cpp` or `<unit>.linear.hpp/.cpp`. Read `<unit>.idea.md` and `intrinsics/include/nlc_intrinsics.hpp` before lowering. Extend the intrinsic header only when an operation has no suitable intrinsic.

## Output

Produce `<unit>.intrinsic.hpp` plus `<unit>.intrinsic.cpp` when needed. When the target includes rv64/RVV assembly inspection or downstream asm freezing, also produce `<unit>.intrinsic.s` from `<unit>.intrinsic.cpp` with LLVM/Clang at `-O2`; do not use `-O0` because spill-heavy debug assembly obscures the vector schedule.

```cpp
#include "intrinsics/include/nlc_intrinsics.hpp"
```

Use this command shape for rv64/RVV assembly artifacts, adjusting include paths and unit names as needed:

```bash
clang++ -std=c++20 -O2 --target=riscv64-linux-gnu -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> -S <unit-dir>/<unit>.intrinsic.cpp \
  -o <unit-dir>/<unit>.intrinsic.s
```

Also compile an object with the same flags when feasible to prove the emitted assembly is accepted by LLVM's assembler:

```bash
clang++ -std=c++20 -O2 --target=riscv64-linux-gnu -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> -c <unit-dir>/<unit>.intrinsic.cpp \
  -o /tmp/<unit>.intrinsic.rv64.O2.o
```

When `qemu-riscv64` and `riscv64-linux-gnu-g++` are available, compile and run an RV64 smoke/proof runner that compares the intrinsic stage or final wrapper against the scalar reference. Install prerequisites with `scripts/install_qemu_rv64.sh` when they are missing. Use this command shape:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> \
  <unit-dir>/<unit>.ref.cpp <unit-dir>/<unit>.intrinsic.cpp <unit-dir>/<unit>.cpp \
  <unit-dir>/<unit>.rv64.proof.cpp \
  -o /tmp/<unit>.rv64.proof

qemu-riscv64 -L /usr/riscv64-linux-gnu /tmp/<unit>.rv64.proof
```

If there is no checked-in `<unit>.rv64.proof.cpp`, create a temporary runner that covers the proof contract's required cases and tail sizes. Keep the generated test focused on stage equivalence rather than benchmarking.

## Lowering Rules

- Replace loads, stores, arithmetic, comparisons, selects, rounding/conversion operations, transcendental approximations, `vsetvl`, and prefetch placeholders with `nlc::` intrinsic calls when available.
- Preserve the one-operation-per-line shape where possible.
- Preserve intrinsic calls in a mechanically expandable form for the later `$nlc-inline-asm-expansion` stage; avoid hiding hot-path RVV operations behind opaque helper functions unless the helper is also generated in the same artifact.
- Keep scalar reference semantics available through the intrinsic header.
- Add missing intrinsics as small templates or overloads with both semantic `*_ref` behavior and a clear `*_hw` hook when hardware lowering is intended.
- Do not emit final inline asm directly in user code unless `<unit>.idea.md` explicitly asks for that final stage. Prefer hiding asm behind `nlc_intrinsics.hpp`.
- Do not overwrite earlier stage artifacts.
- Keep `.s` artifacts optimized for inspection and asm-freezing by using `-O2`; if an unoptimized comparison is useful, write it under a distinct name such as `<unit>.intrinsic.O0.s` and do not treat it as the canonical assembly artifact.

## Ref/RVV Interface Contract

Lower generated code against the backend-neutral surface in `intrinsics/include/nlc_intrinsics.hpp`:

```cpp
using reg_t = nlc::vreg<float>;
constexpr std::size_t lanes = nlc::vreg_traits<float>::lanes;

auto full = nlc::add(lhs, rhs);
auto tail = nlc::add(lhs, rhs, remaining);
```

- `nlc::vreg<T>` is a reference struct with `.data[]` in the ref backend, but an RVV native vector alias in the RVV backend. Generated intrinsic-stage code must not depend on `.data[]` unless it is explicitly ref-only test/debug code.
- `nlc::vreg_traits<T>::lanes` is the logical step size. The RVV policy uses fixed lane count across scalar widths: `e8,m1`, `e16,m2`, `e32,m4`, `e64,m8`.
- Public generated code should not call `vsetvl` or emit `vsetvli`. RVV backend intrinsics insert full-vector `vsetvli zero, zero, ...` or tail `vsetvli zero, <remaining>, ...` internally.
- For full vector iterations, call two-argument overloads such as `nlc::add(a, b)`.
- For tail iterations or operations that may touch inactive lanes, call three-argument overloads such as `nlc::add(a, b, remaining)`.
- Keep `remaining` as an element count, not bytes.

When adding a new vector intrinsic, add both forms where applicable:

```cpp
inline nlc::vreg<T> op_ref(nlc::vreg<T> lhs, nlc::vreg<T> rhs);
inline nlc::vreg<T> op_ref(nlc::vreg<T> lhs, nlc::vreg<T> rhs, std::size_t remaining);
```

The ref backend may ignore `remaining`; the RVV backend must use it to select the tail `vsetvli` form.

## Naming

Use the header's naming style. Preferred categories:

- `nlc::vsetvl_*`
- `nlc::load_*`
- `nlc::store_*`
- `nlc::add_*`, `nlc::mul_*`, `nlc::sub_*`, `nlc::div_*`
- `nlc::cmp_*`
- `nlc::select_*`
- `nlc::round_to_*`, `nlc::convert_*`
- `nlc::prefetch_read`, `nlc::prefetch_write`
- domain intrinsics such as `nlc::exp_*` only when the operation is intentionally treated as a primitive.

## Completion Check

- Lowered code uses `nlc::` intrinsics for internal operations.
- `intrinsics/include/nlc_intrinsics.hpp` documents semantics sufficiently for AI, tests, and simulators.
- Hardware-specific code is isolated in intrinsic implementations, not spread through the pipeline output.
- Full-vector and tail paths use the same intrinsic names with two-argument and `remaining` overloads.
- Generated intrinsic-stage code does not call `vsetvl` directly.
- `<unit>.intrinsic.s`, when produced, is generated with `-O2` and contains the expected target instructions for the chosen backend.
- RV64/RVV intrinsic output, when the toolchain is available, compiles with `riscv64-linux-gnu-g++ -O2 -march=rv64gcv -mabi=lp64d` and runs under `qemu-riscv64 -L /usr/riscv64-linux-gnu`.
- Hot-path `nlc::` calls remain visible enough for `$nlc-inline-asm-expansion` to inline wrappers from `intrinsics/include/nlc_intrinsics_rvv.hpp`.
