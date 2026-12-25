/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>

using fp::data::Array;
using fp::data::String;
using fp::data::Vector;
using fp::internal::meta::is_same_f;
using fp::internal::meta::IsSameF;
using fp::internal::meta::rebind;
using fp::internal::meta::applied::type_arg;

namespace {
template <typename A>
struct F;

template <typename A>
struct G;

template <typename A, typename B>
struct Pair;

template <typename... Args>
struct Pack;
}  // namespace

TEST(Internal_Meta_Rebind, replaces_the_only_argument) {
    static_assert(std::same_as<rebind<F<int>, double>, F<double>>);
}

TEST(Internal_Meta_Rebind, replaces_a_nested_argument_as_a_whole) {
    using FA = F<G<int>>;
    static_assert(std::same_as<rebind<FA, bool>, F<bool>>);
    static_assert(std::same_as<rebind<FA, G<double>>, F<G<double>>>);
}

TEST(Internal_Meta_Rebind, ignores_only_outer_qualifiers_and_references) {
    using FA = F<int>;
    static_assert(std::same_as<rebind<const FA&, const int&>, F<const int&>>);
    static_assert(std::same_as<rebind<volatile FA&&, const int>, F<const int>>);
}

TEST(Internal_Meta_Rebind, preserves_array_bounds_and_function_signatures) {
    using FA = F<int>;
    static_assert(std::same_as<rebind<FA, int[3]>, F<int[3]>>);
    static_assert(std::same_as<rebind<FA, int(double)>, F<int(double)>>);
}

TEST(Internal_Meta_Rebind, replaces_both_arguments_in_order) {
    using FA = Pair<int, double>;
    static_assert(std::same_as<rebind<FA, bool, int>, Pair<bool, int>>);
    using Result = rebind<const FA&, const int&, volatile bool&&>;
    static_assert(std::same_as<Result, Pair<const int&, volatile bool&&>>);
}

TEST(Internal_Meta_Rebind, replaces_every_argument_of_a_variadic_template) {
    static_assert(std::same_as<rebind<Pack<int>, double>, Pack<double>>);
    using FA = Pack<int, double, bool>;
    using Result = rebind<FA, bool, F<int>, const double&>;
    static_assert(std::same_as<Result, Pack<bool, F<int>, const double&>>);
}

TEST(Internal_Meta_Rebind, replaces_only_the_vector_element) {
    using Result = rebind<const Vector<int>&, String>;
    static_assert(std::same_as<Result, Vector<String>>);
    static_assert(IsSameF<Vector<int>, Result>);
}

TEST(Internal_Meta_Rebind, preserves_the_array_extent) {
    using FA = Array<int, 3>;
    static_assert(std::same_as<rebind<FA, double>, Array<double, 3>>);
    static_assert(std::same_as<rebind<Array<int, 0>, bool>, Array<bool, 0>>);
    static_assert(IsSameF<FA, Array<double, 3>>);
    static_assert(!IsSameF<FA, Array<int, 4>>);
    static_assert(!IsSameF<FA, Vector<int>>);
}

TEST(Internal_Meta_Rebind, compares_only_the_outer_constructor) {
    static_assert(IsSameF<F<int>, F<int>>);
    static_assert(IsSameF<F<int>, F<double>>);
    static_assert(IsSameF<F<G<int>>, F<bool>>);
    static_assert(!IsSameF<F<int>, G<int>>);
    static_assert(!IsSameF<F<G<int>>, G<int>>);
}

TEST(Internal_Meta_Rebind, ignores_outer_qualifiers_when_comparing) {
    static_assert(IsSameF<const F<int>&, volatile F<double>&&>);
    static_assert(!IsSameF<const F<int>&, volatile G<int>&&>);
}

TEST(Internal_Meta_Rebind, ignores_both_arguments_of_a_binary_template) {
    using FA = Pair<int, bool>;
    static_assert(IsSameF<FA, Pair<double, bool>>);
    static_assert(IsSameF<FA, Pair<double, char>>);
    static_assert(!IsSameF<FA, Pack<int, bool>>);
    static_assert(!IsSameF<FA, F<int>>);
}

TEST(Internal_Meta_Rebind, compares_variadic_templates_across_arities) {
    static_assert(IsSameF<Pack<int>, Pack<bool, int, double>>);
    static_assert(IsSameF<Pack<>, Pack<int>>);
}

TEST(Internal_Meta_Rebind, rejects_plain_types) {
    static_assert(!IsSameF<int, int>);
    static_assert(!IsSameF<String, String>);
    static_assert(!IsSameF<int, double>);
    static_assert(!IsSameF<int, F<int>>);
    static_assert(!IsSameF<F<int>, int>);
}

TEST(Internal_Meta_Rebind, law_unary_identity) {
    using FA = F<const G<int>&>;
    static_assert(std::same_as<rebind<FA, type_arg<FA>>, FA>);
}

TEST(Internal_Meta_Rebind, law_preserves_constructor) {
    using FA = F<int>;
    using FAB = Pair<char, double>;
    static_assert(is_same_f<FA, rebind<FA, G<bool>>>);
    static_assert(is_same_f<FAB, rebind<FAB, int, bool>>);
}

TEST(Internal_Meta_Rebind, law_extracts_exact_replacement) {
    using B = const G<double>&;
    using FB = rebind<F<int>, B>;
    static_assert(std::same_as<type_arg<FB>, B>);
}

TEST(Internal_Meta_Rebind, law_last_rebind_wins) {
    using FA = F<int>;
    using FAB = Pair<int, bool>;
    static_assert(
      std::same_as<rebind<rebind<FA, char>, double>, rebind<FA, double>>
    );
    static_assert(
      std::same_as<
        rebind<rebind<FAB, char, int>, bool, double>, rebind<FAB, bool, double>>
    );
}

TEST(Internal_Meta_Rebind, law_extracts_both_replacements_exactly) {
    using A = const char*;
    using B = int[3];
    using Result = rebind<Pair<int, bool>, A, B>;
    static_assert(std::same_as<type_arg<Result, 1>, A>);
    static_assert(std::same_as<type_arg<Result, 2>, B>);
}

TEST(Internal_Meta_Rebind, law_binary_round_trip) {
    using FA = Pair<const int&, G<int>>;
    static_assert(
      std::same_as<rebind<FA, type_arg<FA, 1>, type_arg<FA, 2>>, FA>
    );
}
