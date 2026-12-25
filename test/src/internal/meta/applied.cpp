/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>
#include <cstddef>
#include <initializer_list>

using namespace fp::data;
using namespace fp::internal::meta::applied;
using namespace fp::test;

namespace {
template <typename A, typename B = Unit>
struct WithDefault {};

template <typename FA>
concept HasDefaultTypeArg = requires { typename type_arg<FA>; };

template <typename FA, std::size_t N>
concept HasTypeArg = requires { typename type_arg<FA, N>; };
}  // namespace

TEST(Internal_Meta_Applied, rejects_plain_types) {
    static_assert(applied_arity<int> == 0);
    static_assert(!is_applied<const Unit&>);
    static_assert(!is_unary_applied<int>);
    static_assert(!is_binary_applied<int>);
}

TEST(Internal_Meta_Applied, recognises_unary_application) {
    using FA = StructFunctor<int>;
    static_assert(applied_arity<FA> == 1);
    static_assert(is_applied<FA>);
    static_assert(is_unary_applied<const FA&>);
    static_assert(!is_binary_applied<FA>);
}

TEST(Internal_Meta_Applied, recognises_binary_application) {
    using FA = Either<int, double>;
    static_assert(applied_arity<FA> == 2);
    static_assert(is_applied<FA>);
    static_assert(!is_unary_applied<FA>);
    static_assert(is_binary_applied<volatile FA&&>);
}

TEST(Internal_Meta_Applied, counts_only_outer_arguments) {
    using FA = StructFunctor<Either<int, double>>;
    static_assert(applied_arity<const FA&> == 1);
    static_assert(applied_arity<Either<FA, FA>> == 2);
}

TEST(Internal_Meta_Applied, counts_defaulted_arguments) {
    static_assert(applied_arity<WithDefault<int>> == 2);
    static_assert(is_binary_applied<WithDefault<int>>);
    static_assert(!is_unary_applied<WithDefault<int>>);
}

TEST(Internal_Meta_Applied, counts_variadic_arguments) {
    static_assert(applied_arity<Tuple<>> == 0);
    static_assert(!is_applied<Tuple<>>);
    static_assert(is_unary_applied<Tuple<int>>);
    static_assert(is_binary_applied<Tuple<int, double>>);

    using Triple = Tuple<int, double, bool>;
    static_assert(applied_arity<Triple> == 3);
    static_assert(is_applied<Triple>);
    static_assert(!is_unary_applied<Triple>);
    static_assert(!is_binary_applied<Triple>);
}

TEST(Internal_Meta_Applied, recognises_only_tuples) {
    static_assert(is_tuple<Tuple<>>);
    static_assert(is_tuple<Tuple<int>>);
    static_assert(is_tuple<const Tuple<int, Tuple<double, bool>>&>);
    static_assert(!is_tuple<int>);
    static_assert(!is_tuple<StructFunctor<Tuple<int>>>);
    static_assert(!is_tuple<Either<int, double>>);
}

TEST(Internal_Meta_Applied, selects_the_only_argument_by_default) {
    using Fn = double (*)(int);
    using FA = StructFunctor<Fn>;
    static_assert(std::same_as<type_arg<FA>, Fn>);
    static_assert(std::same_as<type_arg<FA, 1>, Fn>);
    static_assert(std::same_as<type_arg<StructMonad<FA>>, FA>);
}

TEST(Internal_Meta_Applied, selects_binary_arguments_by_position) {
    using Fn = double (*)(int);
    using FA = Either<String, Fn>;
    static_assert(std::same_as<type_arg<FA, 1>, String>);
    static_assert(std::same_as<type_arg<FA, 2>, Fn>);
    static_assert(std::same_as<type_arg<WithDefault<int>, 1>, int>);
    static_assert(std::same_as<type_arg<WithDefault<int>, 2>, Unit>);
}

TEST(Internal_Meta_Applied, counts_positions_from_one_for_larger_packs) {
    using FA = Tuple<int, double, bool, String>;
    static_assert(std::same_as<type_arg<FA, 3>, bool>);
    static_assert(std::same_as<type_arg<FA, 4>, String>);
}

TEST(Internal_Meta_Applied, ignores_only_outer_qualifiers_and_references) {
    using FA = Either<const int&, double&&>;
    static_assert(std::same_as<type_arg<const FA&, 1>, const int&>);
    static_assert(std::same_as<type_arg<volatile FA&&, 2>, double&&>);
    static_assert(std::same_as<type_arg<StructFunctor<const int>>, const int>);
}

TEST(Internal_Meta_Applied, preserves_arrays_and_function_types) {
    using Rows = const int (&)[2][3];
    using FA = WithDefault<int[3], int(double)>;
    static_assert(std::same_as<type_arg<FA, 1>, int[3]>);
    static_assert(std::same_as<type_arg<FA, 2>, int(double)>);
    static_assert(std::same_as<type_arg<StructFunctor<Rows>>, Rows>);
}

TEST(Internal_Meta_Applied, preserves_arguments_without_normalisation) {
    using List = std::initializer_list<int>;
    using FA = Either<int*, const char*>;
    static_assert(std::same_as<type_arg<FA, 1>, int*>);
    static_assert(std::same_as<type_arg<FA, 2>, const char*>);
    static_assert(std::same_as<type_arg<StructFunctor<List>>, List>);
    static_assert(std::same_as<type_arg<StructFunctor<void>>, void>);
}

TEST(Internal_Meta_Applied, requires_a_position_for_multiple_arguments) {
    static_assert(HasDefaultTypeArg<StructFunctor<int>>);
    static_assert(!HasDefaultTypeArg<Either<int, double>>);
    static_assert(!HasDefaultTypeArg<WithDefault<int>>);
    static_assert(!HasDefaultTypeArg<Tuple<int, double, bool>>);
}

TEST(Internal_Meta_Applied, rejects_missing_and_out_of_range_arguments) {
    static_assert(!HasDefaultTypeArg<int>);
    static_assert(!HasTypeArg<int, 1>);
    static_assert(!HasDefaultTypeArg<Tuple<>>);
    static_assert(!HasTypeArg<Tuple<>, 1>);
    static_assert(!HasTypeArg<StructFunctor<int>, 0>);
    static_assert(!HasTypeArg<StructFunctor<int>, 2>);
    static_assert(!HasTypeArg<Either<int, double>, 3>);
}
