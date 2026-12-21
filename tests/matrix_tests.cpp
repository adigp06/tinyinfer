#include "tinyinfer/matrix.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <stdexcept>

TEST(MatrixTest, DimensionsAndZeroInitialisation) {
    tinyinfer::Matrix matrix(2, 3);

    EXPECT_EQ(matrix.rows(), 2);
    EXPECT_EQ(matrix.columns(), 3);

    for (std::size_t row = 0; row < matrix.rows(); ++row) {
        for (std::size_t column = 0; column < matrix.columns(); ++column) {
            EXPECT_FLOAT_EQ(matrix.at(row, column), 0.0F);
        }
    }
}

TEST(MatrixTest, SetAndAt) {
    tinyinfer::Matrix matrix(2, 3);

    matrix.set(0, 0, 10.0F);
    matrix.set(0, 1, 20.0F);
    matrix.set(0, 2, 30.0F);
    matrix.set(1, 0, 40.0F);
    matrix.set(1, 1, 50.0F);
    matrix.set(1, 2, 60.0F);

    EXPECT_FLOAT_EQ(matrix.at(0, 0), 10.0F);
    EXPECT_FLOAT_EQ(matrix.at(0, 1), 20.0F);
    EXPECT_FLOAT_EQ(matrix.at(0, 2), 30.0F);
    EXPECT_FLOAT_EQ(matrix.at(1, 0), 40.0F);
    EXPECT_FLOAT_EQ(matrix.at(1, 1), 50.0F);
    EXPECT_FLOAT_EQ(matrix.at(1, 2), 60.0F);
}

TEST(MatrixTest, InvalidDimensionsThrow) {
    EXPECT_THROW(tinyinfer::Matrix(0, 3), std::invalid_argument);
    EXPECT_THROW(tinyinfer::Matrix(3, 0), std::invalid_argument);
}

TEST(MatrixTest, InvalidIndicesThrow) {
    tinyinfer::Matrix matrix(2, 3);

    EXPECT_THROW(matrix.at(2, 0), std::out_of_range);
    EXPECT_THROW(matrix.at(0, 3), std::out_of_range);
    EXPECT_THROW(matrix.set(2, 0, 1.0F), std::out_of_range);
    EXPECT_THROW(matrix.set(0, 3, 1.0F), std::out_of_range);
}
