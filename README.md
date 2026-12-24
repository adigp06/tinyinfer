# TinyInfer

TinyInfer is an educational neural-network inference engine implemented in
C++. The project focuses on understanding numerical representation,
quantisation, and performance from first principles.

## Current status

Milestone 2 is complete locally. It contains a small row-major `Matrix`
type with:

- positive row and column dimensions;
- zero-initialised contiguous `float` storage;
- checked element access and mutation;
- matrix-vector multiplication with input-shape validation;
- a GoogleTest executable registered with CTest.

Dense layers, model loading, FP32 inference, quantisation, and benchmarks are
not implemented yet.

## Build and test

From the project root:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The project currently requires a C++17 compiler and CMake 3.16 or newer.

## Project records

- [Development log](docs/development_log.md)
- [Experiments](docs/experiments.md)
- [Bug record](docs/bugs.md)
- [Limitations and unfinished features](docs/limitations.md)
- [Benchmark results](docs/benchmarks.md)
