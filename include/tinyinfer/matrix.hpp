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

private:
    std::size_t flat_index(std::size_t row, std::size_t column) const;

    std::size_t rows_;
    std::size_t columns_;
    std::vector<float> data_;
};

}  // namespace tinyinfer

#endif  // TINYINFER_MATRIX_HPP
