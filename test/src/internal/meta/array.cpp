/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <initializer_list>
#include <span>
#include <type_traits>

using namespace fp::data;
using namespace fp::internal::meta::array;

TEST(Internal_Meta_Array, recognises_bounded_c_arrays) {
    static_assert(is_fixed_array<int[3]>);
    static_assert(is_fixed_array<int* [3]>);
}

TEST(Internal_Meta_Array, recognises_fixed_arrays) {
    static_assert(is_fixed_array<Array<int, 3>>);
    static_assert(is_fixed_array<Array<int, 0>>);
}

TEST(Internal_Meta_Array, recognises_multidimensional_arrays) {
    static_assert(is_fixed_array<const int (&)[2][3]>);
    static_assert(is_fixed_array<const Matrix<int, 2, 3>&>);
    static_assert(is_fixed_array<Array<Array<int, 3>, 2>&&>);
}

TEST(Internal_Meta_Array, recognises_character_arrays_and_string_literals) {
    static_assert(is_fixed_array<char[4]>);
    static_assert(is_fixed_array<decltype("hello")>);
    static_assert(is_array_like<decltype("hello")>);
    static_assert(!is_array_like<const char*>);
}

TEST(Internal_Meta_Array, rejects_unbounded_arrays_and_pointers) {
    static_assert(!is_array_like<int[]>);
    static_assert(!is_array_like<int[][3]>);
    static_assert(!is_array_like<int*>);
    static_assert(!is_array_like<int (*)[3]>);
}

TEST(Internal_Meta_Array, recognises_initializer_lists) {
    static_assert(is_init_list<std::initializer_list<int>>);
    static_assert(is_init_list<std::initializer_list<String>>);
}

TEST(Internal_Meta_Array, distinguishes_vectors_from_arrays_and_lists) {
    static_assert(is_vector<const Vector<Unit>&>);
    static_assert(is_vector<Vector<Array<int, 2>>&&>);
    static_assert(!is_vector<Array<Unit, 2>>);
    static_assert(!is_vector<std::initializer_list<Unit>>);
}

TEST(Internal_Meta_Array, distinguishes_fixed_arrays_from_initializer_lists) {
    static_assert(!is_init_list<int[3]>);
    static_assert(!is_init_list<Array<int, 3>>);
    static_assert(!is_fixed_array<std::initializer_list<int>>);
}

TEST(Internal_Meta_Array, ignores_cv_qualifiers_and_references) {
    static_assert(is_fixed_array<const int (&)[3]>);
    static_assert(is_fixed_array<volatile Array<int, 3>&>);
    static_assert(is_init_list<const std::initializer_list<int>&>);
    static_assert(is_array_like<const Array<char, 0>&>);
    static_assert(is_array_like<std::initializer_list<int>&&>);
}

TEST(Internal_Meta_Array, classifies_only_the_outer_type) {
    static_assert(is_fixed_array<Array<Vector<int>, 3>>);
    static_assert(is_init_list<std::initializer_list<Array<int, 3>>>);
    static_assert(!is_array_like<Vector<Array<int, 3>>>);
}

TEST(
  Internal_Meta_Array,
  recognises_fixed_arrays_and_initializer_lists_as_array_like
) {
    static_assert(is_array_like<int[3]>);
    static_assert(is_array_like<Array<int, 3>>);
    static_assert(is_array_like<std::initializer_list<int>>);
}

TEST(Internal_Meta_Array, excludes_scalars_and_other_ranges) {
    static_assert(!is_array_like<int>);
    static_assert(!is_array_like<Vector<int>>);
    static_assert(!is_array_like<const Vector<Vector<int>>&>);
    static_assert(!is_array_like<String>);
    static_assert(!is_array_like<std::span<int, 3>>);
}

TEST(Internal_Meta_Array, traits_and_concepts_agree) {
    using Fixed = const Array<int, 3>&;
    using List = const std::initializer_list<int>&;
    using View = std::span<int, 3>;

    const auto fixed = []<IsFixedArray A>(const A&) -> void {};
    const auto list = []<IsInitList A>(const A&) -> void {};
    const auto array = []<IsArrayLike A>(const A&) -> void {};

    static_assert(
      is_fixed_array<Fixed> == std::is_invocable_v<decltype(fixed), Fixed>
    );
    static_assert(
      is_init_list<List> == std::is_invocable_v<decltype(list), List>
    );
    static_assert(
      is_array_like<Fixed> == std::is_invocable_v<decltype(array), Fixed>
    );
    static_assert(
      is_array_like<List> == std::is_invocable_v<decltype(array), List>
    );
    static_assert(
      is_array_like<View> == std::is_invocable_v<decltype(array), View>
    );
}

TEST(Internal_Meta_Array, array_like_constrains_template_parameters) {
    const auto accept = []<typename A>(const A&) -> void
        requires IsArrayLike<A>
    {};
    static_assert(std::is_invocable_v<decltype(accept), const int (&)[3]>);
    static_assert(std::is_invocable_v<decltype(accept), Array<int, 2>>);
    static_assert(
      std::is_invocable_v<decltype(accept), std::initializer_list<int>>
    );
    static_assert(!std::is_invocable_v<decltype(accept), Vector<int>>);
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
