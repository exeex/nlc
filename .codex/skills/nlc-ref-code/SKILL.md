---
name: nlc-ref-code
description: Generate UNIT.ref.hpp/.cpp scalar C++ reference IR from an NLC UNIT.idea.md contract. Use after nlc-idea when Codex must implement the requested computation as clear portable scalar C++ without vector intrinsics, inline asm, loop restructuring, prefetching, or hardware-specific lowering.
---

# NLC Ref Code

## Input

Read `<unit>.idea.md` first. If it is missing, use `nlc-idea` before this skill.

## Output

Produce `<unit>.ref.hpp` plus `<unit>.ref.cpp` when a separate implementation or test harness is useful. The code must be the semantic reference IR for all later lowering stages.

Use the same public operation name that later stages will preserve. Put reusable declarations and inline/template implementations in the header; put non-template out-of-line code in the `.cpp`.

Also produce proof artifacts when `Proof Contract` requires generated inputs/outputs:

- `<unit>.ref.vectors.jsonl`: deterministic input/output vectors.
- `<unit>.ref.proof.cpp`: a small generator or runner when vectors are generated from code.

## Requirements

- Use portable C++20 or earlier unless `<unit>.idea.md` requires otherwise.
- Prefer simple scalar loops and standard headers.
- Use explicit function signatures and types.
- Keep one source of truth for constants used by the algorithm.
- Avoid vector intrinsics, inline asm, target builtins, prefetches, and custom NLC intrinsics.
- Make edge-case behavior match `<unit>.idea.md`.
- Add a small test harness only when it directly proves `Expected Proof`.
- Do not skip the `.ref` stage suffix even if the file is header-only.
- Do not proceed if `<unit>.idea.md` has `State: draft` or unresolved proof blocking questions.

## Numeric Code

- For approximate functions, name the approximation method in a comment near the constants.
- Keep reference code readable over clever. Later skills depend on obvious data dependencies.
- Make tolerance and domain assumptions visible in constants or checks.

## Proof Vector Rules

Read `Proof Contract` from `<unit>.idea.md` and make it executable.

- Generate vectors from the declared oracle, not from the implementation under test.
- Include required corner cases before random or stress cases.
- Use deterministic seeds for generated values.
- Store floating-point values in a reproducible form. Prefer decimal plus hexfloat when useful.
- Include tolerance metadata in each JSONL record or in a header record.
- Ensure tolerance metadata matches dtype and operation from `<unit>.idea.md`; do not hardcode f32 tolerances for f16, bf16, f64, integer, or accumulation-heavy operators.
- For vector functions, store lane-wise inputs and expected outputs.
- For math functions such as `exp`, record the oracle name, precision, cast policy, and platform assumptions.
- For framework or library oracles such as PyTorch CPU, ONNX Runtime CPU, OpenCV CPU, NumPy, Eigen, BLAS/LAPACK, or MPFR, record exact package/library name, version when available, device/backend, dtype, layout, and any environment assumptions.
- If the oracle is external or unavailable in the current environment, still generate the proof runner skeleton and mark vectors as pending only when `<unit>.idea.md` allows deferred oracle generation. Otherwise stop and report the missing oracle dependency.

Use this JSONL shape unless the idea contract specifies another format:

```json
{"meta":{"unit":"exp","oracle":"std::exp(double)","abs_error":1e-6,"rel_error":1e-6,"ulp_error":null,"seed":0}}
{"case":"zero","input":{"x":0.0},"expected":{"y":1.0}}
{"case":"positive_one","input":{"x":1.0},"expected":{"y":2.718281828459045}}
```

For `exp(float)` with libm proof, a valid policy is:

- Compute oracle with `std::exp(static_cast<double>(x))`.
- Cast or compare according to `<unit>.idea.md`.
- Accept if any declared tolerance mode passes, such as `abs <= 1e-6 || rel <= 1e-6`.
- Make NaN, infinities, overflow, underflow, and signed zero behavior explicit.

For framework-backed proof, a valid policy is:

- Run the declared CPU oracle with deterministic settings.
- Convert inputs and outputs through the dtype/layout specified in `<unit>.idea.md`.
- Save exact inputs, expected outputs, tolerance metadata, oracle version, and backend in `<unit>.ref.vectors.jsonl`.
- Keep the generated scalar C++ ref semantically aligned with the oracle, even if the oracle runner is implemented in another language or tool.
- For operation-specific domains, generate vectors that cover the declared meaningful range and boundary behavior, not just uniform random values.

## Completion Check

Before finishing, verify:

- Every `Goal` and `Semantics` item in `<unit>.idea.md` has corresponding scalar behavior.
- Every `Proof Contract` item has either generated proof artifacts or a clear reason it is not applicable.
- `<unit>.ref.vectors.jsonl` contains enough inputs and expected outputs to validate downstream stages.
- Every `Out of Scope` item is absent.
- The code can serve as the baseline for expression linearization.

When RV64/RVV downstream validation is in scope, keep the reference API easy to link into a cross-compiled proof runner. A later stage may compile the reference and intrinsic/final artifacts with:

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> \
  <unit-dir>/<unit>.ref.cpp <unit-dir>/<unit>.intrinsic.cpp <unit-dir>/<unit>.cpp \
  <unit-dir>/<unit>.rv64.proof.cpp \
  -o /tmp/<unit>.rv64.proof

qemu-riscv64 -L /usr/riscv64-linux-gnu /tmp/<unit>.rv64.proof
```

Do not make the reference stage depend on RVV headers or QEMU; it should remain portable and linkable from the RV64 proof runner.
