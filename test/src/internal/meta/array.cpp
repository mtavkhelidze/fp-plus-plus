/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <initializer_list>
#include <span>

using namespace fp::data;
using fp::internal::array::array_like;
using fp::internal::array::is_array_like;
using fp::internal::array::is_initializer_list;
using fp::internal::array::owned_array_t;

TEST(Internal_Meta_Array, recognises_bounded_arrays_and_initializer_lists) {
    static_assert(is_array_like<const int (&)[2][3]>);
    static_assert(is_array_like<char[4]>);
    static_assert(is_array_like<const Array<char, 0>&>);
    static_assert(is_array_like<Array<Array<int, 3>, 2>&&>);
    static_assert(is_array_like<const std::initializer_list<int>&>);
    static_assert(is_initializer_list<const std::initializer_list<int>&>);
    static_assert(!is_initializer_list<Array<int, 2>>);
    static_assert(!is_array_like<int[]>);
    static_assert(!is_array_like<const char*>);
}

TEST(Internal_Meta_Array, excludes_existing_vectors_and_other_ranges) {
    static_assert(!is_array_like<Vector<int>>);
    static_assert(!is_array_like<const Vector<Vector<int>>&>);
    static_assert(is_array_like<const Matrix<int, 2, 3>&>);
    static_assert(!is_array_like<String>);
    static_assert(!is_array_like<std::span<int, 3>>);
}

TEST(Internal_Meta_Array, array_like_constrains_template_parameters) {
    static_assert(std::same_as<decltype(is_array_like<int>), const bool>);
    const auto accept = []<array_like A>(A&&) {};
    static_assert(std::invocable<decltype(accept), const int (&)[3]>);
    static_assert(std::invocable<decltype(accept), Array<int, 2>>);
    static_assert(std::invocable<decltype(accept), std::initializer_list<int>>);
    static_assert(!std::invocable<decltype(accept), Vector<int>>);
}

TEST(Internal_Meta_Array, owned_arrays_preserve_native_extents) {
    using Grid = Array<Array<int, 3>, 2>;
    static_assert(std::same_as<owned_array_t<int (&)[2][3]>, Grid>);
    static_assert(std::same_as<owned_array_t<Grid>, Grid>);
    static_assert(std::same_as<owned_array_t<int>, int>);
}
