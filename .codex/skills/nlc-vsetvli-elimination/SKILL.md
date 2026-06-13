---
name: nlc-vsetvli-elimination
description: Optimize NLC RVV inline-asm C++ such as UNIT.inline_asm.cpp into UNIT.inline_asm_opt.cpp by eliminating redundant vsetvli/vsetvl setup while preserving RVV tail semantics, traceability comments, and proof equivalence against UNIT.ref.
---

# NLC VSETVLI Elimination

## Role

Optimize the RVV inline-asm stage after `$nlc-inline-asm-expansion`. This stage removes redundant `vsetvli` setup from `<unit>.inline_asm.cpp` and emits `<unit>.inline_asm_opt.hpp/.cpp/.s`.

Do not change the mathematical algorithm, public input/output semantics, polynomial coefficients, range-reduction constants, special-value behavior, memory access order, or vector register allocation model.

## Input

Start from:

- `<unit>.idea.md`
- `<unit>.ref.hpp/.cpp`
- `<unit>.inline_asm.hpp`
- `<unit>.inline_asm.cpp`
- `<unit>.rv64.proof.cpp` when present

For `example/exp`, expected inputs are:

```text
example/exp/exp.idea.md
example/exp/exp.ref.hpp
example/exp/exp.ref.cpp
example/exp/exp.inline_asm.hpp
example/exp/exp.inline_asm.cpp
example/exp/exp.rv64.proof.cpp
```

Treat `<unit>.inline_asm.cpp` as source of truth. Use `<unit>.inline_asm.s` only for inspection.

## Output

Produce:

```text
<unit-dir>/<unit>.inline_asm_opt.hpp
<unit-dir>/<unit>.inline_asm_opt.cpp
<unit-dir>/<unit>.inline_asm_opt.s
```

Keep earlier stage artifacts unchanged. Final `<unit>.hpp/.cpp` may wrap `<unit>_inline_asm_opt` only after validation passes.

For `example/exp`, expected outputs are:

```text
example/exp/exp.inline_asm_opt.hpp
example/exp/exp.inline_asm_opt.cpp
example/exp/exp.inline_asm_opt.s
```

## Optimization Rules

- Preserve function shape and rename predictably:
  - `<unit>_inline_asm` -> `<unit>_inline_asm_opt`
  - `<unit>_scalar_inline_asm` -> `<unit>_scalar_inline_asm_opt`
  - helper suffixes `_inline_asm` -> `_inline_asm_opt`
- Preserve `// NLC intrinsic:` traceability comments. When a `vsetvli` is removed, leave the following intrinsic comment attached to the remaining asm block.
- Track RVV vector state as `(SEW, LMUL, tail policy, mask policy, source)`.
- A `vsetvli zero, zero, e32, m4, ta, ma` sets max-length `e32,m4,ta,ma`.
- A `vsetvli zero, <remaining>, e32, m4, ta, ma` sets tail-length `e32,m4,ta,ma` for the active chunk.
- Remove a `vsetvli` only when the immediately preceding live vector state is identical and no intervening code can change `vl` or `vtype`.
- Treat calls to helper functions that contain RVV asm as clobbering vector state unless they are inlined into the same function and audited locally.
- Treat scalar control flow, function calls, loops, and unknown inline asm as vector-state barriers unless proven otherwise.
- Do not move memory operations across side-effecting code. Eliminate setup instructions in place.
- Do not remove the first `vsetvli` before a vector load/store, conversion, arithmetic operation, or broadcast in a basic block unless the incoming state is provably identical on all paths.
- Do not replace element-count tail setup with max setup when the operation consumes or produces memory for a partial tail.
- Do not manually name RVV registers. Keep compiler constraints such as `"=vr"`, `"vr"`, `"r"`, and `"f"`.

## Practical Pattern

The initial inline-asm expansion often emits:

```cpp
asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
asm volatile("vfmv.v.f %0, %1" : "=vr"(c6_v) : "f"(c6));
asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
asm volatile("vfmv.v.f %0, %1" : "=vr"(c5_v) : "f"(c5));
```

This may become:

```cpp
asm volatile("vsetvli zero, zero, e32, m4, ta, ma");
asm volatile("vfmv.v.f %0, %1" : "=vr"(c6_v) : "f"(c6));
asm volatile("vfmv.v.f %0, %1" : "=vr"(c5_v) : "f"(c5));
```

But do not remove a transition like:

```cpp
asm volatile("vsetvli zero, %0, e32, m4, ta, ma" : : "r"(remaining));
asm volatile("vle32.v %0, (%1)" : "=vr"(x_v) : "r"(x + i));
```

because it establishes tail length for memory access.

## Validation

Before finishing:

- Confirm expected files exist and earlier artifacts are unchanged.
- Confirm `<unit>.inline_asm_opt.cpp` has fewer textual `vsetvli` occurrences than `<unit>.inline_asm.cpp`.
- Confirm no vector asm block lost its adjacent `// NLC intrinsic:` mapping.
- Compile optimized stage for RV64/RVV:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> -c <unit-dir>/<unit>.inline_asm_opt.cpp \
  -o /tmp/<unit>.inline_asm_opt.rv64.o
```

- Generate optimized assembly with `-O2`, not `-O0`:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> -S <unit-dir>/<unit>.inline_asm_opt.cpp \
  -o <unit-dir>/<unit>.inline_asm_opt.s
```

- For readable checked-in assembly, strip compiler-emitted assembler comment lines such as `#APP`, `#NO_APP`, and `# <line> ...` after generation, then verify the stripped assembly still assembles:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -fno-asynchronous-unwind-tables -fno-exceptions -fno-rtti \
  -fno-ident -fno-verbose-asm \
  -I. -I<unit-dir> -S <unit-dir>/<unit>.inline_asm_opt.cpp \
  -o /tmp/<unit>.inline_asm_opt.raw.s

sed '/^[[:space:]]*#/d' /tmp/<unit>.inline_asm_opt.raw.s \
  > <unit-dir>/<unit>.inline_asm_opt.s

riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -c <unit-dir>/<unit>.inline_asm_opt.s \
  -o /tmp/<unit>.inline_asm_opt.stripped_s.o
```

- Run a QEMU proof comparing optimized output against `<unit>.ref` over the proof contract and tail sizes:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> \
  <unit-dir>/<unit>.ref.cpp <unit-dir>/<unit>.inline_asm_opt.cpp \
  <unit-dir>/<unit>.rv64.proof.cpp \
  -o /tmp/<unit>.inline_asm_opt.rv64.proof

qemu-riscv64 -L /usr/riscv64-linux-gnu /tmp/<unit>.inline_asm_opt.rv64.proof
```

If `<unit>.rv64.proof.cpp` only calls `<unit>_inline_asm`, create or adapt a temporary proof runner for `<unit>_inline_asm_opt`; do not weaken the proof.

## Stop Conditions

Stop and report a precise diagnostic when:

- Control flow makes incoming vector state ambiguous.
- A removed `vsetvli` could affect a tail memory operation, conversion, or operation with active-lane semantics.
- RV64 compilation rejects the optimized inline asm.
- QEMU proof differs from `<unit>.ref`.
- The optimization would require reordering vector operations or manually allocating registers.
