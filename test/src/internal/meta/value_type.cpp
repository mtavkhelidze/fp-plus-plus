/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>

using namespace fp::data;
using namespace fp::internal::meta::applied;
using namespace fp::test;

namespace {
template <typename L, typename A = int>
struct WithDefault {};

template <typename FA>
concept HasValueType = requires { typename value_type<FA>; };
}  // namespace

TEST(Internal_Meta_ValueType, extracts_unary_argument) {
    static_assert(std::same_as<value_type<StructFunctor<int>>, int>);
    static_assert(std::same_as<value_type<StructMonad<double>>, double>);
}

TEST(Internal_Meta_ValueType, selects_right_argument_of_either) {
    static_assert(std::same_as<value_type<Either<int, double>>, double>);
    static_assert(std::same_as<value_type<Either<double, int>>, int>);
}

TEST(Internal_Meta_ValueType, selects_defaulted_right_argument) {
    static_assert(std::same_as<value_type<WithDefault<double>>, int>);
    static_assert(std::same_as<value_type<WithDefault<double, bool>>, bool>);
}

TEST(Internal_Meta_ValueType, removes_only_the_outer_constructor) {
    using FA = StructFunctor<int>;
    using GA = Either<bool, double>;
    static_assert(std::same_as<value_type<StructFunctor<GA>>, GA>);
    static_assert(std::same_as<value_type<Either<bool, FA>>, FA>);
}

TEST(Internal_Meta_ValueType, decays_outer_and_value_types) {
    using FA = StructFunctor<const int&>;
    using GA = Either<bool, volatile double&&>;
    static_assert(std::same_as<value_type<const FA&>, int>);
    static_assert(std::same_as<value_type<volatile GA&&>, double>);
}

TEST(Internal_Meta_ValueType, matches_exact_value_type) {
    static_assert(is_value_type<StructFunctor<int>, int>);
    static_assert(!is_value_type<StructFunctor<int>, const int&>);
    static_assert(is_value_type<Either<int, double>, double>);
    static_assert(!is_value_type<Either<int, double>, int>);
}

TEST(Internal_Meta_ValueType, compares_values_across_constructors) {
    using FA = StructFunctor<int>;
    static_assert(is_same_value_type<FA, FA>);
    static_assert(is_same_value_type<FA, StructMonad<int>>);
    static_assert(is_same_value_type<const FA&, Either<bool, const int&>>);
    static_assert(is_same_value_type<Either<double, int>, Either<bool, int>>);
    static_assert(!is_same_value_type<FA, StructFunctor<double>>);
    static_assert(!is_same_value_type<Either<int, double>, FA>);
}

TEST(Internal_Meta_ValueType, rejects_unsupported_arities) {
    static_assert(HasValueType<StructFunctor<int>>);
    static_assert(HasValueType<Either<int, double>>);
    static_assert(!HasValueType<int>);
    static_assert(!HasValueType<Tuple<>>);
    static_assert(!HasValueType<Tuple<int, double, bool>>);
    static_assert(!is_value_type<int, int>);
    static_assert(!is_same_value_type<StructFunctor<int>, Tuple<>>);
}
