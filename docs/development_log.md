# Technical Development Log

## Milestone 1 — Matrix representation

**Status:** Complete locally; understanding checkpoint reviewed.

### Goal

Represent a two-dimensional matrix using owned, contiguous FP32 storage.

### Decisions

- Use a specialised two-dimensional `Matrix` type before introducing a
  general N-dimensional tensor type.
- Store values in a flat `std::vector<float>`.
- Use row-major layout.
- Require positive row and column dimensions.
- Zero-initialise newly constructed matrices.
- Check element access and throw for invalid coordinates.
- Keep the public interface in `include/` and implementation in `src/`.
- Use a dependency-free test executable registered with CTest for the first
  milestone.

### Mathematical model

For a matrix with `c` columns, element `(i, j)` maps to flat storage index:

```text
index(i, j) = i · c + j
```

### Verification

The project configured, built, and passed its initial matrix test suite:

```text
1/1 test passed
```

### Checkpoint outcome

The indexing and matrix-boundary reasoning was already covered during the
mentoring discussion. The learner chose explicit exceptions for invalid
access and understood that bounds checking prevents invalid memory access and
undefined behaviour.

The checkpoint exercises are recorded in
`docs/milestone-1-checkpoint.md`; the additional negative/fractional-value
test remains a useful optional exercise rather than a blocker.

### Next step

Design matrix-vector multiplication for the affine layer operation:

```text
z = W · x + b
```
