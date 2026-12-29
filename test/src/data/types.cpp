/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>
#include <utility>

using namespace fp::data;

TEST(Data_Types, pair_uses_the_standard_pair) {
    static_assert(std::is_same_v<Pair<int, String>, std::pair<int, String>>);
}

TEST(Data_Types, matrix_has_a_fixed_number_of_rows_and_columns) {
    static_assert(std::is_same_v<Matrix<int, 2, 3>, Array<Array<int, 3>, 2>>);
    static_assert(Matrix<int, 0, 3>{}.empty());
    static_assert(Matrix<int, 2, 0>{}.size() == 2);
    static_assert(Matrix<int, 2, 0>{}[0].empty());
}
