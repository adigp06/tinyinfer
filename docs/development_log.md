# Technical Development Log

## Milestone 1 — Matrix representation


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
- Use GoogleTest, acquired through CMake `FetchContent`, for unit tests.
- Register GoogleTest cases with CTest using `gtest_discover_tests`.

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

### Next step

Design matrix-vector multiplication for the affine layer operation:

```text
z = W · x + b
```
