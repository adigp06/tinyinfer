#ifndef TINYINFER_MATRIX_HPP
#define TINYINFER_MATRIX_HPP

#include <cstddef>
#include <vector>

namespace tinyinfer {

class Matrix {
public:
    Matrix(std::size_t rows, std::size_t columns);

    std::size_t rows() const;
    std::size_t columns() const;

    float at(std::size_t row, std::size_t column) const;
    void set(std::size_t row, std::size_t column, float value);

    // Multiply this matrix by a column vector: output = matrix * input.
    // The input length must match the matrix column count.
    std::vector<float> multiply(const std::vector<float>& input) const;

private:
    std::size_t flat_index(std::size_t row, std::size_t column) const;

    std::size_t rows_;
    std::size_t columns_;
    std::vector<float> data_;
};

}  // namespace tinyinfer

#endif  // TINYINFER_MATRIX_HPP
