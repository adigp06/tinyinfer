#include "tinyinfer/matrix.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void require_close(float actual, float expected, const std::string& message) {
    constexpr float tolerance = 1.0e-6F;
    require(std::fabs(actual - expected) <= tolerance, message);
}

template <typename Exception, typename Function>
void require_throws(Function function, const std::string& message) {
    try {
        function();
    } catch (const Exception&) {
        return;
    } catch (...) {
        throw std::runtime_error(message + " (wrong exception type)");
    }

    throw std::runtime_error(message + " (no exception)");
}

void test_dimensions_and_zero_initialisation() {
    tinyinfer::Matrix matrix(2, 3);

    require(matrix.rows() == 2, "matrix should report its row count");
    require(matrix.columns() == 3, "matrix should report its column count");

    for (std::size_t row = 0; row < matrix.rows(); ++row) {
        for (std::size_t column = 0; column < matrix.columns(); ++column) {
            require_close(matrix.at(row, column), 0.0F,
                          "new matrix values should be zero");
        }
    }
}

void test_set_and_at() {
    tinyinfer::Matrix matrix(2, 3);

    matrix.set(0, 0, 10.0F);
    matrix.set(0, 1, 20.0F);
    matrix.set(0, 2, 30.0F);
    matrix.set(1, 0, 40.0F);
    matrix.set(1, 1, 50.0F);
    matrix.set(1, 2, 60.0F);

    require_close(matrix.at(0, 0), 10.0F, "wrong value at (0, 0)");
    require_close(matrix.at(0, 1), 20.0F, "wrong value at (0, 1)");
    require_close(matrix.at(0, 2), 30.0F, "wrong value at (0, 2)");
    require_close(matrix.at(1, 0), 40.0F, "wrong value at (1, 0)");
    require_close(matrix.at(1, 1), 50.0F, "wrong value at (1, 1)");
    require_close(matrix.at(1, 2), 60.0F, "wrong value at (1, 2)");
}

void test_invalid_dimensions_throw() {
    require_throws<std::invalid_argument>(
        [] { tinyinfer::Matrix matrix(0, 3); },
        "zero rows should be rejected");
    require_throws<std::invalid_argument>(
        [] { tinyinfer::Matrix matrix(3, 0); },
        "zero columns should be rejected");
}

void test_invalid_indices_throw() {
    tinyinfer::Matrix matrix(2, 3);

    require_throws<std::out_of_range>(
        [&] { static_cast<void>(matrix.at(2, 0)); },
        "an invalid row should be rejected by at");
    require_throws<std::out_of_range>(
        [&] { static_cast<void>(matrix.at(0, 3)); },
        "an invalid column should be rejected by at");
    require_throws<std::out_of_range>(
        [&] { matrix.set(2, 0, 1.0F); },
        "an invalid row should be rejected by set");
    require_throws<std::out_of_range>(
        [&] { matrix.set(0, 3, 1.0F); },
        "an invalid column should be rejected by set");
}

}  // namespace

int main() {
    try {
        test_dimensions_and_zero_initialisation();
        test_set_and_at();
        test_invalid_dimensions_throw();
        test_invalid_indices_throw();
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All matrix tests passed.\n";
    return 0;
}
