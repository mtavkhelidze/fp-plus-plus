/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <initializer_list>
#include <type_traits>

using namespace fp::data;
using namespace fp::internal::meta::applied;

namespace {
template <typename... Args>
struct F {};

template <typename A>
using WithUnit = F<A, Unit>;

template <typename A, typename B = bool>
struct WithDefault {};
}  // namespace

TEST(Internal_Meta_Applied, rejects_plain_types) {
    static_assert(applied_arity<int> == 0);
    static_assert(!is_applied<const int&>);
    static_assert(!is_unary_applied<int>);
    static_assert(!is_binary_applied<int>);
}

TEST(Internal_Meta_Applied, recognises_unary_application) {
    using FA = F<int>;
    static_assert(applied_arity<FA> == 1);
    static_assert(is_applied<FA>);
    static_assert(is_unary_applied<const FA&>);
    static_assert(!is_binary_applied<FA>);
}

TEST(Internal_Meta_Applied, recognises_binary_application) {
    using FA = F<int, double>;
    static_assert(applied_arity<FA> == 2);
    static_assert(is_applied<FA>);
    static_assert(!is_unary_applied<FA>);
    static_assert(is_binary_applied<volatile FA&&>);
}

TEST(Internal_Meta_Applied, counts_only_outer_arguments) {
    using FA = F<F<int, double>>;
    static_assert(applied_arity<const FA&> == 1);
    static_assert(applied_arity<F<FA, FA>> == 2);
}

TEST(Internal_Meta_Applied, counts_defaulted_arguments) {
    static_assert(applied_arity<WithDefault<int>> == 2);
    static_assert(is_binary_applied<WithDefault<int>>);
    static_assert(!is_unary_applied<WithDefault<int>>);
}

TEST(Internal_Meta_Applied, treats_string_as_an_atomic_type) {
    static_assert(applied_arity<String> == 0);
    static_assert(!is_applied<const String&>);
    static_assert(std::is_same_v<type_arg<F<String>>, String>);
}

TEST(Internal_Meta_Applied, vector_exposes_only_its_element_type) {
    static_assert(applied_arity<Vector<int>> == 1);
    static_assert(is_unary_applied<const Vector<int>&>);
    static_assert(std::is_same_v<type_arg<Vector<int>>, int>);
    static_assert(std::is_same_v<type_arg<Vector<String>, 1>, String>);
}

TEST(Internal_Meta_Applied, array_exposes_its_element_type_at_any_extent) {
    static_assert(applied_arity<Array<int, 3>> == 1);
    static_assert(is_unary_applied<Array<int, 0>>);
    static_assert(std::is_same_v<type_arg<const Array<int, 3>&>, int>);
    static_assert(std::is_same_v<type_arg<Array<const int, 0>>, const int>);
}

TEST(Internal_Meta_Applied, the_element_of_a_matrix_is_a_row) {
    using Rows = Matrix<int, 2, 3>;
    static_assert(std::is_same_v<type_arg<Rows>, Array<int, 3>>);
    static_assert(std::is_same_v<type_arg<type_arg<Rows>>, int>);
}

TEST(Internal_Meta_Applied, counts_variadic_arguments) {
    static_assert(applied_arity<F<>> == 0);
    static_assert(!is_applied<F<>>);
    static_assert(is_unary_applied<F<int>>);
    static_assert(is_binary_applied<F<int, double>>);

    using Triple = F<int, double, bool>;
    static_assert(applied_arity<Triple> == 3);
    static_assert(is_applied<Triple>);
    static_assert(!is_unary_applied<Triple>);
    static_assert(!is_binary_applied<Triple>);
}

TEST(Internal_Meta_Applied, matches_one_application_of_the_given_constructor) {
    static_assert(is_application_of<F, F<Unit>>);
    static_assert(is_application_of<F, const F<Unit>&>);
    static_assert(!is_application_of<F, Unit>);
    static_assert(!is_application_of<F, Vector<Unit>>);
    static_assert(!is_application_of<F, F<>>);
    static_assert(!is_application_of<F, F<Unit, Unit>>);
}

TEST(Internal_Meta_Applied, preserves_fixed_arguments_of_an_alias) {
    static_assert(is_application_of<WithUnit, F<int, Unit>>);
    static_assert(!is_application_of<WithUnit, F<int, const Unit>>);
}

TEST(Internal_Meta_Applied, selects_the_only_argument_by_default) {
    using Fn = double (*)(int);
    using FA = F<Fn>;
    static_assert(std::is_same_v<type_arg<FA>, Fn>);
    static_assert(std::is_same_v<type_arg<FA, 1>, Fn>);
    static_assert(std::is_same_v<type_arg<F<FA>>, FA>);
}

TEST(Internal_Meta_Applied, selects_binary_arguments_by_position) {
    using Fn = double (*)(int);
    using FA = F<char, Fn>;
    static_assert(std::is_same_v<type_arg<FA, 1>, char>);
    static_assert(std::is_same_v<type_arg<FA, 2>, Fn>);
    static_assert(std::is_same_v<type_arg<WithDefault<int>, 1>, int>);
    static_assert(std::is_same_v<type_arg<WithDefault<int>, 2>, bool>);
}

TEST(Internal_Meta_Applied, counts_positions_from_one_for_larger_packs) {
    using FA = F<int, double, bool, char>;
    static_assert(std::is_same_v<type_arg<FA, 3>, bool>);
    static_assert(std::is_same_v<type_arg<FA, 4>, char>);
}

TEST(Internal_Meta_Applied, ignores_only_outer_qualifiers_and_references) {
    using FA = F<const int&, double&&>;
    static_assert(std::is_same_v<type_arg<const FA&, 1>, const int&>);
    static_assert(std::is_same_v<type_arg<volatile FA&&, 2>, double&&>);
    static_assert(std::is_same_v<type_arg<F<const int>>, const int>);
}

TEST(Internal_Meta_Applied, preserves_arrays_and_function_types) {
    using Rows = const int (&)[2][3];
    using FA = WithDefault<int[3], int(double)>;
    static_assert(std::is_same_v<type_arg<FA, 1>, int[3]>);
    static_assert(std::is_same_v<type_arg<FA, 2>, int(double)>);
    static_assert(std::is_same_v<type_arg<F<Rows>>, Rows>);
}

TEST(Internal_Meta_Applied, preserves_arguments_without_normalisation) {
    using List = std::initializer_list<int>;
    using FA = F<int*, const char*>;
    static_assert(std::is_same_v<type_arg<FA, 1>, int*>);
    static_assert(std::is_same_v<type_arg<FA, 2>, const char*>);
    static_assert(std::is_same_v<type_arg<F<List>>, List>);
    static_assert(std::is_same_v<type_arg<F<void>>, void>);
}
