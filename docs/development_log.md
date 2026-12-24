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

## Milestone 2 — The first neuron primitive

### Goal

Implement the matrix-vector part of an affine layer from first principles:

```text
z = W · x
```

### Decisions

- Keep the first API small by accepting `std::vector<float>` directly.
- Return one output value per matrix row.
- Reject vectors whose length does not equal the matrix column count.
- Keep the implementation as a readable row-by-row dot-product reference path.

### Verification

The GoogleTest suite now checks a hand-calculated 2x3 multiplication:

```text
[1 2 3] [1]   [14]
[4 5 6] [2] = [32]
        [3]
```

It also verifies that mismatched input sizes throw `std::invalid_argument`.

### Next step

Wrap this primitive in an affine layer that adds a bias vector:

```text
z = W · x + b
```
