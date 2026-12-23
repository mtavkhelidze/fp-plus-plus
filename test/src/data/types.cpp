/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <initializer_list>

using namespace fp::data;

TEST(Data_Types, ptr_protects_the_immediate_pointee) {
    static_assert(std::same_as<Ptr<int>, const int*>);
    static_assert(std::same_as<Ptr<void>, const void*>);
    static_assert(std::same_as<Ptr<int*>, int* const*>);
    static_assert(std::same_as<Ptr<const int*>, const int* const*>);
}

TEST(Data_Types, collection_of_values_or_c_strings_is_a_vector) {
    static_assert(std::same_as<fp::Collection<int>, Vector<int>>);
    static_assert(std::same_as<fp::Collection<int*>, Vector<Ptr<int>>>);
    static_assert(std::same_as<fp::Collection<int**>, Vector<Ptr<int*>>>);
    static_assert(std::same_as<fp::Collection<char*>, Vector<String>>);
    static_assert(std::same_as<fp::Collection<const char*>, Vector<String>>);
    static_assert(std::same_as<fp::Collection<char[3]>, Vector<String>>);
}

TEST(Data_Types, collection_of_rows_is_a_matrix) {
    static_assert(std::same_as<fp::Collection<int* [3]>, Matrix<Ptr<int>>>);
    static_assert(
      std::same_as<fp::Collection<Array<const int, 2>>, Matrix<int>>
    );
    static_assert(std::same_as<fp::Collection<Array<char, 3>>, Matrix<char>>);
    static_assert(std::same_as<fp::Collection<char* [3]>, Matrix<String>>);
    static_assert(
      std::same_as<fp::Collection<const char* [3]>, Matrix<String>>
    );
    static_assert(std::same_as<fp::Collection<char[2][3]>, Matrix<String>>);
    using Row = std::initializer_list<int>;
    static_assert(std::same_as<fp::Collection<Row>, Matrix<int>>);
    static_assert(
      std::same_as<fp::Collection<int[2][3]>, Matrix<Array<int, 3>>>
    );
}
