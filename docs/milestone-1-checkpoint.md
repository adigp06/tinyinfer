# Milestone 1 Checkpoint — Matrix Representation

## Concepts you should now understand

1. **Abstraction**

   A `Matrix` exposes mathematical coordinates while hiding its storage
   representation.

2. **Encapsulation**

   Dimensions and data are private. Callers use public operations instead of
   modifying the internal vector directly.

3. **Invariant**

   A valid matrix maintains:

   ```text
   data.size() = rows · columns
   ```

4. **Row-major storage**

   Complete rows are stored consecutively in one flat vector.

5. **Index mapping**

   For `columns = c`:

   ```text
   index(row, column) = row · c + column
   ```

6. **Bounds checking**

   Coordinates outside the matrix are rejected instead of being allowed to
   produce undefined behaviour.

7. **Const correctness**

   Operations that only inspect a matrix can be marked `const`; operations
   that modify it cannot.

8. **Unit testing**

   Tests specify valid behaviour and failure behaviour.

9. **Build separation**

   Headers describe interfaces, source files contain implementations, and
   CMake connects them into build targets.

## Questions you should be able to answer

1. Why is flat storage useful for numerical data?
2. Why does `data.size()` need to equal `rows · columns`?
3. What is the flat index of `(2, 1)` in a matrix with 4 columns?
4. Why are `(0, 2)` and `(1, 0)` adjacent in a 3-column matrix?
5. Why should invalid coordinates fail explicitly?
6. Why is `at()` `const` while `set()` is not?
7. What is the difference between a matrix and a general tensor?
8. Why is a specialised two-dimensional matrix a reasonable starting point?
9. Which current features are deliberately unfinished?
10. Why should quantisation wait until FP32 inference is correct?

## Small exercises

### Exercise 1 — Index tracing

For a `2 × 4` matrix, calculate the flat indices of:

```text
(0, 0), (0, 3), (1, 0), (1, 3)
```

### Exercise 2 — Boundary reasoning

Identify which accesses are valid for a `2 × 3` matrix:

```text
(0, 0), (1, 2), (2, 0), (0, 3), (1, 1)
```

### Exercise 3 — Test extension

Add a test using negative and fractional values, such as `-2.5` and `3.25`.

### Exercise 4 — Explain the abstraction

Explain why users of `Matrix` should not need to know that values are stored
in a flat vector.

## Tests the implementation must pass

- Valid dimensions are reported correctly.
- New matrices are zero-initialised.
- Values can be set and read at valid coordinates.
- Different coordinates retain independent values.
- Row-major coordinate mapping is correct.
- Invalid row access throws `std::out_of_range`.
- Invalid column access throws `std::out_of_range`.
- Zero rows throw `std::invalid_argument`.
- Zero columns throw `std::invalid_argument`.

## Common mistakes to look for

- Using `rows` instead of `columns` in the flat-index formula.
- Mixing one-based mathematical notation with zero-based C++ indexing.
- Checking the flat index but not the original row and column bounds.
- Allowing zero dimensions accidentally.
- Forgetting to mark read-only methods `const`.
- Exposing `data_` publicly and breaking the invariant.
- Testing only successful cases and not invalid input.
- Moving to optimisation before correctness is established.

## Checkpoint outcome

The indexing and boundary exercises were already covered during the
mentoring discussion. The learner understands the row-major index formula
and selected explicit exceptions for invalid access.

The additional negative/fractional-value test is recommended practice but is
not a blocker for the next milestone.

## Promotion condition

Milestone 1 is complete. The next milestone is matrix-vector multiplication.
If any concept becomes unclear while implementing it, pause and revisit this
checkpoint before continuing.
