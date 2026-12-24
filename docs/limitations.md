# Limitations and Unfinished Features

## Current limitations- Working on them soon

- Only a two-dimensional `Matrix` abstraction exists.
- The element type is fixed to `float`.
- No vector abstraction exists yet; matrix-vector multiplication currently
  accepts `std::vector<float>` directly.
- No general matrix arithmetic exists yet.
- Matrix-vector multiplication is implemented, but it is not yet wrapped in a
  dense or affine layer.
- No dense layer exists yet.
- No activation functions exist yet.
- No model file format or loader exists yet.
- No Python-trained model is connected to the C++ project.
- No FP32 end-to-end inference exists yet.
- No quantisation exists yet.
- No benchmarks have been run yet.
- The first tests use a small dependency-free test harness rather than a
  general testing framework.

## Ignoring for now - will do later

- Arbitrary-rank tensors
- Matrix views and slicing
- Broadcasting
- Automatic differentiation
- GPU support
- SIMD optimisation
- Multithreading
- Binary model serialisation
- Per-channel quantisation

These features are not of high priority right now so I can keep the early implementation focused on
first-principles correctness.
