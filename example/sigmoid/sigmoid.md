# sigmoid

Implement `sigmoid(x)` for neural-network workloads, following the staged
`example/exp/` lowering flow.

Requested algorithm:

- Use the numerically stable piecewise definition:
  - for `x >= 0`, compute `1 / (1 + exp(-x))`;
  - for `x < 0`, compute `exp(x) / (1 + exp(x))`.
- Reuse the same range-reduced polynomial `exp` strategy demonstrated by
  `example/exp/` inside the sigmoid implementation.
- Generate the complete RV64/RVV intrinsic, inline-assembly, optimized
  inline-assembly, proof, and public-wrapper stages.

Use the existing `exp(x)` proof defaults for this demonstration: contiguous
f32 arrays, finite domain `[-10, 10]`, deterministic seed `0`, special-value
coverage, and `abs <= 1e-5 || rel <= 1e-5`.

All generated artifacts for this unit must stay under `example/sigmoid/`.
