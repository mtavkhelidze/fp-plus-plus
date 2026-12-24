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
using namespace fp::internal::meta::array;

TEST(Internal_Meta_Array, recognises_bounded_arrays_and_initializer_lists) {
    static_assert(IsArrayLike<const int (&)[2][3]>);
    static_assert(IsArrayLike<const Matrix<int, 2, 3>&>);
    static_assert(IsArrayLike<char[4]>);
    static_assert(IsArrayLike<const Array<char, 0>&>);
    static_assert(IsArrayLike<Array<Array<int, 3>, 2>&&>);
    static_assert(IsArrayLike<const std::initializer_list<int>&>);
    static_assert(!IsArrayLike<int[]>);
    static_assert(!IsArrayLike<const char*>);
}

TEST(Internal_Meta_Array, excludes_existing_vectors_and_other_ranges) {
    static_assert(!IsArrayLike<Vector<int>>);
    static_assert(!IsArrayLike<const Vector<Vector<int>>&>);
    static_assert(!IsArrayLike<String>);
    static_assert(!IsArrayLike<std::span<int, 3>>);
}

TEST(Internal_Meta_Array, array_like_constrains_template_parameters) {
    const auto accept = []<IsArrayLike A>(A&&) -> auto {};
    static_assert(std::invocable<decltype(accept), const int (&)[3]>);
    static_assert(std::invocable<decltype(accept), Array<int, 2>>);
    static_assert(std::invocable<decltype(accept), std::initializer_list<int>>);
    static_assert(!std::invocable<decltype(accept), Vector<int>>);
}

TEST(Internal_Meta_Array, distinguishes_fixed_arrays_from_initializer_lists) {
    using Fixed = const Array<int, 0>&;
    using List = const std::initializer_list<int>&;
    static_assert(IsFixedArray<const int (&)[3]>);
    static_assert(IsFixedArray<Fixed> && !IsInitList<Fixed>);
    static_assert(!IsInitList<Array<int, 2>>);
    static_assert(IsInitList<List> && !IsFixedArray<List>);
}
