---
name: nlc-supervisor
description: Orchestrate the staged NLC natural-language compiler pipeline across multiple skills and subagents. Use when Codex must compile a natural-language Markdown request such as exp.md through IR artifacts like UNIT.idea.md, UNIT.ref.hpp/.cpp, UNIT.linear.hpp/.cpp, UNIT.vl.hpp/.cpp, UNIT.prefetch.hpp/.cpp, UNIT.intrinsic.hpp/.cpp, and final UNIT.hpp/.cpp.
---

# NLC Supervisor

## Role

Act as the pipeline controller. Do not personally perform every lowering stage when subagents are available. Assign each stage to the matching skill, verify artifacts, and stop on contract violations with a precise diagnostic.

## Stage Order

Use this default IR sequence:

```text
<unit>.md
  -> <unit>.idea.md
  -> <unit>.ref.hpp        [and optional <unit>.ref.cpp, plus proof vectors]
  -> <unit>.linear.hpp     [and optional <unit>.linear.cpp]
  -> <unit>.vl.hpp         [and optional <unit>.vl.cpp]
  -> <unit>.prefetch.hpp   [and optional <unit>.prefetch.cpp]
  -> <unit>.intrinsic.hpp  [and optional <unit>.intrinsic.cpp and <unit>.intrinsic.s]
  -> <unit>.inline_asm.hpp [and optional <unit>.inline_asm.cpp and <unit>.inline_asm.s]
  -> <unit>.inline_asm_opt.hpp [and optional <unit>.inline_asm_opt.cpp and <unit>.inline_asm_opt.s]
  -> <unit>.hpp           [and optional <unit>.cpp]
```

Skip a stage only when `<unit>.idea.md` explicitly marks it out of scope. Preserve existing completed stages unless the input changed or a prior stage failed validation.

Do not start any lowering stage when `<unit>.idea.md` has `State: draft` or unresolved `Blocking questions`.

When dispatching `$nlc-idea`, require it to clarify proof-blocking choices before producing a complete idea. In Plan mode or any environment with selectable user-input tools, prefer option-based questions for oracle source, domain, tolerance, special-value behavior, and test strategy. Outside those environments, accept plain-text questions but still require the answers to be reflected in `<unit>.idea.md`.

## Skill Mapping

- `<unit>.md -> <unit>.idea.md`: use `$nlc-idea`.
- `<unit>.idea.md -> <unit>.ref.hpp/.cpp` and `<unit>.ref.vectors.jsonl`: use `$nlc-ref-code`.
- `<unit>.ref.hpp/.cpp -> <unit>.linear.hpp/.cpp`: use `$nlc-linearize-cpp`.
- `<unit>.linear.hpp/.cpp -> <unit>.vl.hpp/.cpp`: use `$nlc-vl-loop`.
- `<unit>.vl.hpp/.cpp -> <unit>.prefetch.hpp/.cpp`: use `$nlc-prefetch-pipeline`.
- `<unit>.prefetch.hpp/.cpp -> <unit>.intrinsic.hpp/.cpp` and target assembly when requested: use `$nlc-intrinsic-lowering`.
- `<unit>.intrinsic.hpp/.cpp -> <unit>.inline_asm.hpp/.cpp`: use `$nlc-inline-asm-expansion` when direct inline asm exposure, asm freezing, LLM scheduling, vsetvl cleanup, or real-hardware benchmarking is requested.
- `<unit>.inline_asm.hpp/.cpp -> <unit>.inline_asm_opt.hpp/.cpp`: use `$nlc-vsetvli-elimination` when vsetvli cleanup, asm optimization, or real-hardware benchmarking is requested.
- `<unit>.inline_asm_opt.hpp/.cpp`, `<unit>.inline_asm.hpp/.cpp`, or `<unit>.intrinsic.hpp/.cpp -> <unit>.hpp/.cpp`: finalize only when requested; prefer the last valid lowered stage requested by the idea contract.

## Subagent Dispatch

When subagent tools are available, dispatch one stage per subagent. Give each subagent only:

- The skill to use.
- The input artifact path(s).
- The exact expected output artifact path(s).
- The relevant validation rules from this file.

Require each subagent to report changed files and validation performed. Do not ask a subagent to run multiple lowering stages unless the stage is trivial or the user explicitly requests a compact pass.

## Validation

After each stage:

- Confirm expected files exist and use the required stage suffix.
- Confirm the stage did not overwrite earlier IR artifacts.
- Confirm includes and function names are coherent across the previous and current stage.
- For `.hpp/.cpp` outputs, run a syntax-only C++ compile when feasible.
- For rv64/RVV `<unit>.intrinsic.s` outputs, confirm the assembly was generated from `<unit>.intrinsic.cpp` with LLVM/Clang `-O2`, not `-O0`, and compile an object with the same target flags when feasible.
- For rv64/RVV executable validation, prefer installing prerequisites with `scripts/install_qemu_rv64.sh`, compiling with `riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d`, and running with `qemu-riscv64 -L /usr/riscv64-linux-gnu`.
- For inline-asm expansion, confirm `<unit>.inline_asm.cpp` is generated from `<unit>.intrinsic.cpp` plus `intrinsics/include/nlc_intrinsics_rvv.hpp`, `<unit>.inline_asm.s` is generated with `riscv64-linux-gnu-g++ -O2 -march=rv64gcv -mabi=lp64d`, the `.cpp` compiles with the same flags, and the expanded hot path no longer calls the expanded `nlc::` intrinsics.
- For vsetvli elimination, confirm `<unit>.inline_asm_opt.cpp` preserves inline-asm traceability comments, has fewer textual `vsetvli` occurrences than `<unit>.inline_asm.cpp`, compiles with `riscv64-linux-gnu-g++ -O2 -march=rv64gcv -mabi=lp64d`, emits `<unit>.inline_asm_opt.s` with the same flags, and passes a QEMU proof against `<unit>.ref` when feasible.
- For the idea stage, confirm `Status` is `complete` before dispatching ref generation.
- For the idea stage, confirm the selected oracle matches the user's domain rather than defaulting blindly to libm. Examples include libm or MPFR for scalar math, PyTorch CPU or ONNX Runtime CPU for tensor operators, OpenCV CPU for image operators, and user-provided vectors for custom behavior.
- For the idea stage, confirm tolerance is dtype-aware and operation-aware. Examples include around `1e-6`/`1e-5` for f32 math, around `1e-3` for f16, exact equality for integer/bitwise code, and accumulation-scaled tolerance for reductions or GEMM.
- For the idea stage, confirm input domain is operator-specific rather than a generic default. Examples include exp range, log positive-domain policy, division by zero policy, tensor shape/layout, image border mode, and custom intrinsic architectural constraints.
- For the ref stage, confirm `<unit>.ref.vectors.jsonl` exists when the proof contract requires vectors and that it records oracle, tolerance, and deterministic input/output cases.
- For semantic transforms, compare against `Proof Contract` and `Expected Proof` in `<unit>.idea.md`; add focused tests when the proof requires execution.
- For RVV stages, run a QEMU smoke/proof executable when possible. The runner should compare the current stage or final wrapper against `<unit>.ref` over required proof cases and tail sizes; it is not a substitute for later real-hardware benchmark work.
- If a stage changes the public signature, require the stage output to explain why and update downstream expectations.
- For VL/intrinsic stages, confirm generated code uses `nlc::vreg_traits<T>::lanes` or an equivalent local placeholder for vector steps, passes `remaining` to tail intrinsic overloads, and does not expose `vsetvl`/`vsetvli` in generated user-facing artifacts.

Useful RV64/QEMU command template:

```bash
bash scripts/install_qemu_rv64.sh

riscv64-linux-gnu-g++ -std=c++20 -O2 -march=rv64gcv -mabi=lp64d \
  -I. -I<unit-dir> \
  <unit-dir>/<unit>.ref.cpp <unit-dir>/<unit>.intrinsic.cpp <unit-dir>/<unit>.cpp \
  <unit-dir>/<unit>.rv64.proof.cpp \
  -o /tmp/<unit>.rv64.proof

qemu-riscv64 -L /usr/riscv64-linux-gnu /tmp/<unit>.rv64.proof
```

## Failure Handling

Stop the pipeline when:

- A required input artifact is missing.
- A stage writes an incorrectly named artifact.
- `<unit>.idea.md` is still draft or lacks oracle, domain, tolerance, or test strategy for floating-point code.
- Tail handling, numeric semantics, or scope constraints conflict with `<unit>.idea.md`.
- The intrinsic header lacks a required primitive and the lowering agent cannot add a clear semantic reference implementation.

Report the failed stage, missing or invalid artifact, and the next concrete fix.

## Finalization

The final `<unit>.hpp/.cpp` is not another scratch IR. It is the public compiler output assembled from the last valid lowering stage. Keep intermediate stage files because they are the audit trail, equivalent to `.ll`, `.s`, and `.o` in a conventional compiler pipeline.
