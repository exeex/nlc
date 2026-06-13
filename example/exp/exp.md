# exp

Implement `exp(x)` for neural-network workloads.

Requested algorithm:

- Use range reduction.
- Split `exp(x)` into an integer-scale component and a tail component.
- Convert the integer component to base 2 and implement it with exponent-bit construction / shift-style scaling.
- Approximate the tail component with a polynomial.

All generated artifacts for this unit must stay under `example/exp/`.
