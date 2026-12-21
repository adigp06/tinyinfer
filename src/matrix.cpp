#include "tinyinfer/matrix.hpp"

#include <stdexcept>

namespace tinyinfer {

Matrix::Matrix(std::size_t rows, std::size_t columns)
    : rows_(rows), columns_(columns), data_(rows * columns, 0.0F) {
    if (rows == 0 || columns == 0) {
        throw std::invalid_argument("matrix dimensions must be greater than zero");
    }
}

std::size_t Matrix::rows() const {
    return rows_;
}

std::size_t Matrix::columns() const {
    return columns_;
}

float Matrix::at(std::size_t row, std::size_t column) const {
    return data_.at(flat_index(row, column));
}

void Matrix::set(std::size_t row, std::size_t column, float value) {
    data_.at(flat_index(row, column)) = value;
}

std::size_t Matrix::flat_index(std::size_t row, std::size_t column) const {
    if (row >= rows_ || column >= columns_) {
        throw std::out_of_range("matrix index is out of range");
    }

    return row * columns_ + column;
}

}  // namespace tinyinfer
