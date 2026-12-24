#include "tinyinfer/matrix.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <stdexcept>
#include <vector>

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

TEST(MatrixTest, MatrixVectorMultiplyProducesExpectedOutput) {
    // This 2x3 example makes the reduction visible:
    // [1 2 3] [1]   [14]
    // [4 5 6] [2] = [32]
    //         [3]
    tinyinfer::Matrix matrix(2, 3);
    matrix.set(0, 0, 1.0F);
    matrix.set(0, 1, 2.0F);
    matrix.set(0, 2, 3.0F);
    matrix.set(1, 0, 4.0F);
    matrix.set(1, 1, 5.0F);
    matrix.set(1, 2, 6.0F);

    const std::vector<float> output = matrix.multiply({1.0F, 2.0F, 3.0F});

    ASSERT_EQ(output.size(), 2);
    EXPECT_FLOAT_EQ(output[0], 14.0F);
    EXPECT_FLOAT_EQ(output[1], 32.0F);
}

TEST(MatrixTest, MatrixVectorMultiplyRejectsWrongInputSize) {
    // A matrix with three columns can only multiply a vector with three values.
    tinyinfer::Matrix matrix(2, 3);

    EXPECT_THROW(matrix.multiply({1.0F, 2.0F}), std::invalid_argument);
    EXPECT_THROW(matrix.multiply({1.0F, 2.0F, 3.0F, 4.0F}),
                 std::invalid_argument);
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
