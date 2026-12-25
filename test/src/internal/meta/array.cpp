/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <cstdint>
#include <initializer_list>
#include <span>

using namespace fp::data;
using namespace fp::internal::meta::array;

TEST(Internal_Meta_Array, recognises_bounded_c_arrays) {
    static_assert(IsFixedArray<int[3]>);
    static_assert(IsFixedArray<int* [3]>);
}

TEST(Internal_Meta_Array, recognises_fixed_arrays) {
    static_assert(IsFixedArray<Array<int, 3>>);
    static_assert(IsFixedArray<Array<int, 0>>);
}

TEST(Internal_Meta_Array, recognises_multidimensional_arrays) {
    static_assert(IsFixedArray<const int (&)[2][3]>);
    static_assert(IsFixedArray<const Matrix<int, 2, 3>&>);
    static_assert(IsFixedArray<Array<Array<int, 3>, 2>&&>);
}

TEST(Internal_Meta_Array, recognises_character_arrays_and_string_literals) {
    static_assert(IsFixedArray<char[4]>);
    static_assert(IsFixedArray<decltype("hello")>);
    static_assert(IsArrayLike<decltype("hello")>);
    static_assert(!IsArrayLike<const char*>);
}

TEST(Internal_Meta_Array, rejects_unbounded_arrays_and_pointers) {
    static_assert(!IsArrayLike<int[]>);
    static_assert(!IsArrayLike<int[][3]>);
    static_assert(!IsArrayLike<int*>);
    static_assert(!IsArrayLike<int (*)[3]>);
}

TEST(Internal_Meta_Array, recognises_initializer_lists) {
    static_assert(IsInitList<std::initializer_list<int>>);
    static_assert(IsInitList<std::initializer_list<String>>);
}

TEST(Internal_Meta_Array, distinguishes_fixed_arrays_from_initializer_lists) {
    static_assert(!IsInitList<int[3]>);
    static_assert(!IsInitList<Array<int, 3>>);
    static_assert(!IsFixedArray<std::initializer_list<int>>);
}

TEST(Internal_Meta_Array, ignores_cv_qualifiers_and_references) {
    static_assert(IsFixedArray<const int (&)[3]>);
    static_assert(IsFixedArray<volatile Array<int, 3>&>);
    static_assert(IsInitList<const std::initializer_list<int>&>);
    static_assert(IsArrayLike<const Array<char, 0>&>);
    static_assert(IsArrayLike<std::initializer_list<int>&&>);
}

TEST(Internal_Meta_Array, classifies_only_the_outer_type) {
    static_assert(IsFixedArray<Array<Vector<int>, 3>>);
    static_assert(IsInitList<std::initializer_list<Array<int, 3>>>);
    static_assert(!IsArrayLike<Vector<Array<int, 3>>>);
}

TEST(
  Internal_Meta_Array,
  recognises_fixed_arrays_and_initializer_lists_as_array_like
) {
    static_assert(IsArrayLike<int[3]>);
    static_assert(IsArrayLike<Array<int, 3>>);
    static_assert(IsArrayLike<std::initializer_list<int>>);
}

TEST(Internal_Meta_Array, excludes_scalars_and_other_ranges) {
    static_assert(!IsArrayLike<int>);
    static_assert(!IsArrayLike<Vector<int>>);
    static_assert(!IsArrayLike<const Vector<Vector<int>>&>);
    static_assert(!IsArrayLike<String>);
    static_assert(!IsArrayLike<std::span<int, 3>>);
}

TEST(Internal_Meta_Array, traits_and_concepts_agree) {
    using Fixed = const Array<int, 3>&;
    using List = const std::initializer_list<int>&;
    using View = std::span<int, 3>;

    static_assert(is_fixed_array<Fixed> == IsFixedArray<Fixed>);
    static_assert(is_init_list<List> == IsInitList<List>);
    static_assert(is_array_like<Fixed> == IsArrayLike<Fixed>);
    static_assert(is_array_like<List> == IsArrayLike<List>);
    static_assert(is_array_like<View> == IsArrayLike<View>);
}

TEST(Internal_Meta_Array, array_like_constrains_template_parameters) {
    const auto accept = []<typename A>(const A&) -> void
        requires IsArrayLike<A>
    {};
    static_assert(std::invocable<decltype(accept), const int (&)[3]>);
    static_assert(std::invocable<decltype(accept), Array<int, 2>>);
    static_assert(std::invocable<decltype(accept), std::initializer_list<int>>);
    static_assert(!std::invocable<decltype(accept), Vector<int>>);
}

namespace {
enum class Kind : std::uint8_t { ArrayLike, Fixed, List };
}  // namespace

// @sig: classify :: IsArrayLike A => A -> Kind
template <typename A>
    requires IsArrayLike<A>
static constexpr auto classify(const A& /*xs*/) -> Kind {
    return Kind::ArrayLike;
}

// @sig: classify :: IsFixedArray A => A -> Kind
template <typename A>
    requires IsFixedArray<A>
static constexpr auto classify(const A& /*xs*/) -> Kind {
    return Kind::Fixed;
}

// @sig: classify :: IsInitList A => A -> Kind
template <typename A>
    requires IsInitList<A>
static constexpr auto classify(const A& /*xs*/) -> Kind {
    return Kind::List;
}

TEST(Internal_Meta_Array, selects_the_more_specific_overload) {
    constexpr int xs[3]{};
    static_assert(classify(xs) == Kind::Fixed);
    static_assert(classify(Array<int, 3>{}) == Kind::Fixed);
    static_assert(classify(std::initializer_list<int>{}) == Kind::List);
}
