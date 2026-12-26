/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <memory>

using namespace fp::data;

TEST(Data_Types, ptr_protects_the_immediate_pointee) {
    static_assert(std::same_as<Ptr<int>, const int*>);
    static_assert(std::same_as<Ptr<void>, const void*>);
    static_assert(std::same_as<Ptr<int*>, int* const*>);
    static_assert(std::same_as<Ptr<const int*>, const int* const*>);
}

TEST(Data_Types, smart_pointer_aliases_preserve_the_pointee_type) {
    static_assert(std::same_as<fp::Shared<Unit>, std::shared_ptr<Unit>>);
    static_assert(
      std::same_as<fp::Shared<const Unit>, std::shared_ptr<const Unit>>
    );
    static_assert(std::same_as<fp::Unique<Unit>, std::unique_ptr<Unit>>);
    static_assert(
      std::same_as<fp::Unique<const Unit>, std::unique_ptr<const Unit>>
    );
}

TEST(Data_Types, matrix_has_a_fixed_number_of_rows_and_columns) {
    static_assert(std::same_as<Matrix<int, 2, 3>, Array<Array<int, 3>, 2>>);
    static_assert(Matrix<int, 0, 3>{}.empty());
    static_assert(Matrix<int, 2, 0>{}.size() == 2);
    static_assert(Matrix<int, 2, 0>{}[0].empty());
}
