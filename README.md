# NLC: Natural Language Compiler

NLC is a demonstration project for a narrow compiler strategy: turn
operator-level natural-language requests into verified, target-specialized
compute kernels.

The key idea is to push performance-critical kernels toward the assembly limit
of a target backend. NLC does not rely on LLVM auto-vectorization or generic
instruction-scheduling heuristics to discover that path from ordinary source
code. Those heuristics are useful for broad programs, but they are often the
wrong abstraction for custom NN kernels:

- Custom instructions and special `-mcpu` behavior are hard to exploit through
  generic vectorization and scheduling passes.
- Getting a new fast path into LLVM can require a large amount of backend,
  intrinsic, cost-model, and library plumbing before the real bottleneck is even
  visible.
- Register allocation is necessarily conservative for general programs, which
  can leave performance on the table in hand-shaped kernels.
- Auto-vectorization is fragile for complex algorithms with range reduction,
  polynomial evaluation, masks, tails, and mixed scalar/vector state.
- Conventional RVV codegen has limited ability to express software-pipelined
  schedules. That makes it difficult to compete with VLIW-style DSP kernels
  using normal compiler paths alone.

NLC attacks those problems by keeping operator intent explicit through each
lowering stage, then emitting and optimizing target-specific assembly directly.

NLC is not trying to replace LLVM as a general-purpose compiler. The project
targets a smaller and more practical setting: neural-network runtimes, where a
model is already lowered into a finite set of well-defined tensor operators such
as Torch ATen core ops or ONNX Runtime kernels.

In that setting, each kernel can start from a precise contract:

- dtype, layout, and shape family
- numeric domain and edge-case policy
- oracle and tolerance
- target hardware features
- proof and benchmark requirements

With those constraints available up front, NLC can optimize the operator
directly instead of rediscovering intent from generic C/C++ or LLVM IR.

## End-to-End Example

The current demo starts from this request:

```markdown
Implement `exp(x)` for neural-network workloads.

Requested algorithm:

- Use range reduction.
- Split `exp(x)` into an integer-scale component and a tail component.
- Convert the integer component to base 2 and implement it with exponent-bit
  construction / shift-style scaling.
- Approximate the tail component with a polynomial.

All generated artifacts for this unit must stay under `example/exp/`.
```

NLC lowers that request through auditable stages and produces an RV64/RVV kernel.
The final assembly contains the expected vector range reduction, polynomial tail
approximation, and store path:

```asm
.L21:
  # vector impl of exp(x)
  vsetvli zero, a2, e32, m4, ta, ma
  vle32.v v8, (s2)
  vsetvli zero, zero, e32, m4, ta, ma
  vfmv.v.f v4, fs8
  vfmul.vv v4, v8, v4
  vsetvli zero, a2, e32, m4, ta, ma
  vfcvt.x.f.v v4, v4
  vfcvt.f.x.v v12, v4
  vsetvli zero, zero, e32, m4, ta, ma
  vfmv.v.f v16, fs7
  vfmul.vv v12, v12, v16
  vfsub.vv v8, v8, v12
  vsetvli zero, a2, e32, m4, ta, ma
  vadd.vx v4, v4, s7
  vsll.vi v4, v4, 23
  vmv.v.v v4, v4
  vsetvli zero, zero, e32, m4, ta, ma
  vfmv.v.f v0, fs6
  vfmv.v.f v28, fs5
  vfmv.v.f v24, fs4
  vfmv.v.f v20, fs3
  vfmv.v.f v12, fs2
  vfmv.v.f v16, fs1
  vfmul.vv v0, v8, v0
  vfadd.vv v28, v28, v0
  vfmul.vv v28, v8, v28
  vfadd.vv v24, v24, v28
  vfmul.vv v24, v8, v24
  vfadd.vv v20, v20, v24
  vfmul.vv v20, v8, v20
  vfadd.vv v12, v12, v20
  vfmul.vv v12, v8, v12
  vfadd.vv v12, v16, v12
  vfmul.vv v8, v8, v12
  vfadd.vv v16, v16, v8
  vfmul.vv v4, v4, v16
  vsetvli zero, a2, e32, m4, ta, ma
  vse32.v v4, (s3)
```

The point of the demo is the workflow: NLC starts from operator intent, records
the proof contract, emits readable staged artifacts, and ends with
target-specific assembly that can still be regenerated and audited.

## Why This Shape Works

Traditional compiler stacks are built for broad correctness:

- C/C++ and LLVM IR must represent arbitrary programs.
- Auto-vectorization has to infer intent from generic code.
- ISA backends need stable instruction models and cost models.
- Compute libraries must support many chips, dtypes, layouts, and edge cases.

Neural-network operator kernels are narrower:

- The operator set is finite.
- The schema is known.
- Tensor contracts are explicit.
- Approximation is often allowed within a tolerance.
- The oracle can be Torch, ONNX Runtime, libm, MPFR, or recorded vectors.
- Deployment usually targets one backend at a time.

NLC exploits that narrower contract. The compiler can specialize around the
actual operator semantics, target backend, and accepted approximation policy.
That makes optimizations such as vector-length strategy, polynomial selection,
prefetching, register scheduling, and vendor instruction selection much more
direct.

## Case Study: `exp(x)`

The active example lives in [example/exp](example/exp). It implements an f32
elementwise `exp(x)` kernel for neural-network workloads.

The normalized contract includes:

- input: contiguous `float x[0:n] -> y[0:n]`
- finite approximation domain: `[-10, 10]`
- oracle: `std::exp(double)` cast to `float`
- tolerance: `abs <= 1e-5 || rel <= 1e-5`
- special values: `NaN`, `+Inf`, `-Inf`, `+0`, `-0`, and subnormal inputs
- proof vectors: deterministic fixed cases plus random cases

The scalar reference algorithm is:

```cpp
constexpr float kLn2 = 0.69314718055994530942f;
constexpr float kInvLn2 = 1.44269504088896340736f;

int k = static_cast<int>(std::nearbyint(x * kInvLn2));
float r = x - static_cast<float>(k) * kLn2;

float scale = bit_cast_f32((k + 127) << 23);  // 2^k
float tail = poly_exp_tail(r);
float y = scale * tail;
```

The generated artifacts are staged so each step can be inspected:

```text
example/exp/exp.md
  -> exp.idea.md
  -> exp.ref.hpp / exp.ref.cpp / exp.ref.vectors.jsonl
  -> exp.linear.hpp / exp.linear.cpp
  -> exp.vl.hpp / exp.vl.cpp
  -> exp.prefetch.hpp / exp.prefetch.cpp
  -> exp.intrinsic.hpp / exp.intrinsic.cpp / exp.intrinsic.s
  -> exp.inline_asm.hpp / exp.inline_asm.cpp / exp.inline_asm.s
  -> exp.inline_asm_opt.hpp / exp.inline_asm_opt.cpp / exp.inline_asm_opt.s
  -> exp.hpp / exp.cpp
```

The public wrapper currently calls the optimized inline-assembly stage:

```cpp
#include "exp.hpp"
#include "exp.inline_asm_opt.hpp"

namespace example::exp {

void exp(const float* x, float* y, std::size_t n) noexcept {
  exp_inline_asm_opt(x, y, n);
}

}  // namespace example::exp
```

## Staged Lowering Model

NLC keeps the lowering path explicit:

```text
natural-language intent
  -> proof contract
  -> scalar reference
  -> linear IR
  -> vector-length loop IR
  -> prefetch stage
  -> semantic intrinsics
  -> inline assembly
  -> target peephole passes
  -> proof artifacts
```

The output can approach native assembly quality, but the development artifact
remains readable and regenerable.

## Intrinsics Layer

The project separates semantic intrinsics from target lowering.

Reference intrinsics live in:

```text
intrinsics/include/nlc_intrinsics_ref.hpp
```

These define operation semantics in a way that proof code and AI-assisted
lowering can both understand. For example, a fused multiply-add intrinsic should
first expose the clean intent:

```cpp
namespace nlc {

template <class T>
inline T fma_ref(T a, T b, T c) {
  return std::fma(a, b, c);  // semantic intent: a * b + c, fused when possible
}

template <vreg_concept V>
inline V fma_ref(V a, V b, V c) {
  V out{};
  for (std::size_t i = 0; i < V::lanes; ++i) {
    out.data[i] = std::fma(a.data[i], b.data[i], c.data[i]);
  }
  return out;
}

template <class T>
inline T fma(T a, T b, T c) {
  return fma_ref(a, b, c);
}

}  // namespace nlc
```

RVV and custom-target intrinsics live in:

```text
intrinsics/include/nlc_intrinsics_rvv.hpp
```

Those intrinsics map clean semantic operations to target assembly. Standard RVV
often uses destructive accumulator forms:

```asm
# out = c + a * b
vmv.v.v   out, c
vfmacc.vv out, a, b

# out = c + scalar * a
vmv.v.v   out, c
vfmacc.vf out, scalar, a
```

The upper IR should still express the operation plainly:

```cpp
out = nlc::fma(a, b, c);  // a * b + c
```

The RVV lowering pass handles the destructive accumulator form, register moves,
and any target-specific instruction selection.

## Why Custom Instructions Matter

RV64/RVV is used here as a stand-in for a small NPU-like backend. The same
workflow applies to a custom RV-derived core, such as a Xuantie-style in-house
RISC-V core with vendor instructions.

Standard RVV does not provide a `.vvf` three-form suffix. Floating scalar forms
use `.vf`; integer scalar forms use `.vx`. FMA instructions are also destructive
accumulator operations:

```asm
vfmacc.vf acc, fs, x  # acc = acc + fs * x
```

Fast NN math operators such as `exp(x)`, `sigmoid(x)`, `tanh(x)`, and
`softmax(x)` often reduce to range handling plus polynomial or rational
approximations:

```cpp
acc = coeff5;
acc = r * acc + coeff4;
acc = r * acc + coeff3;
acc = r * acc + coeff2;
acc = r * acc + coeff1;
acc = r * acc + coeff0;
```

A custom RVV-derived core can add a vendor instruction whose semantics are
closer to the compiler IR, for example:

```asm
vendor.vfmadd.vvf vd, vs1, vs2, fs3
# vd = vs1 * vs2 + fs3
```

or a polynomial-friendly form:

```asm
vendor.vpolyfma.vf vd, vs, fs_mul, fs_add
# vd = vd * fs_mul + fs_add
```

The exact encoding is not the important part. The important part is deployment
cost: with NLC, a new target instruction can be introduced as a local lowering
rule, then the affected operator kernels can be regenerated. A traditional
compiler stack would usually require ISA modeling, backend instruction
selection, scheduling, intrinsic exposure, library dispatch, and long-term
upstream maintenance.

## Building a Specialized Compute Library

For an in-house RV core, the workflow is:

1. Define the operator contract: ATen or ONNX schema, dtype, layout, numeric
   domain, oracle, tolerance, and target features.
2. Implement reference intrinsics in
   `intrinsics/include/nlc_intrinsics_ref.hpp`.
3. Implement target intrinsics in `intrinsics/include/nlc_intrinsics_rvv.hpp`,
   mapping semantic operations to standard RVV or vendor assembly.
4. Generate staged artifacts: scalar reference, linear IR, vector-length loop
   IR, prefetch stage, intrinsic stage, inline assembly, and target peephole
   optimizations.
5. Prove and benchmark against ATen, ONNX Runtime, libm, MPFR, recorded vectors,
   QEMU, simulators, and real hardware.

Instead of hand-writing and maintaining hundreds of RVV kernels, a team
maintains:

- operator contracts
- a small semantic intrinsic layer
- target-specific lowering skills
- proof and benchmark harnesses

When the core changes, regenerate the library.

## Verification

For `example/exp`, the repository currently verifies:

- scalar reference against `std::exp(double)` cast to `float`
- deterministic proof vectors
- RV64/RVV object compilation
- stripped readable assembly generation
- QEMU proof of `exp_inline_asm_opt` against `exp_ref`
- final public `example::exp::exp()` wrapper against `exp_ref`

Useful commands:

```bash
g++ -std=c++20 -O2 -Iexample/exp \
  example/exp/exp.ref.cpp example/exp/exp.ref.proof.cpp \
  -o /tmp/exp_ref_proof

/tmp/exp_ref_proof --check
```

```bash
riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -Iexample/exp \
  example/exp/exp.ref.cpp \
  example/exp/exp.inline_asm_opt.cpp \
  example/exp/exp.rv64.proof.cpp \
  -o /tmp/exp.inline_asm_opt.rv64.proof

qemu-riscv64 -L /usr/riscv64-linux-gnu \
  /tmp/exp.inline_asm_opt.rv64.proof
```

## Project Status

This repository is a demonstration project. Not every optimization pass is
implemented. The important claim is the workflow:

- the input threshold is low because each unit starts from an operator-level
  contract
- maintenance cost is low because stages are regenerated and audited
- performance can approach native assembly because the final stages are
  target-specific

The demo uses `exp(x)`, but the intended scale is the operator set used by Torch
ATen and ONNX Runtime. With a few hundred operators, this approach can produce a
specialized compute library for a custom RVV-derived backend faster than a
traditional hand-written library or compiler-backend effort.
