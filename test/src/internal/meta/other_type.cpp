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
concept HasOtherType = requires { typename other_type<FA>; };
}  // namespace

TEST(Internal_Meta_OtherType, selects_left_argument_of_either) {
    static_assert(std::same_as<other_type<Either<int, double>>, int>);
    static_assert(std::same_as<other_type<Either<double, int>>, double>);
}

TEST(Internal_Meta_OtherType, preserves_first_argument_with_defaulted_second) {
    static_assert(std::same_as<other_type<WithDefault<double>>, double>);
    static_assert(std::same_as<other_type<WithDefault<double, bool>>, double>);
}

TEST(Internal_Meta_OtherType, decays_qualifiers_and_preserves_nesting) {
    using L = Either<bool, int>;
    static_assert(std::same_as<other_type<const Either<const L&, int>&>, L>);
    static_assert(std::same_as<other_type<volatile Either<int&&, L>&&>, int>);
}

TEST(Internal_Meta_OtherType, matches_exact_other_type) {
    using FA = Either<const int&, double>;
    static_assert(is_other_type<FA, int>);
    static_assert(!is_other_type<FA, const int&>);
    static_assert(!is_other_type<FA, double>);
}

TEST(Internal_Meta_OtherType, compares_first_arguments_across_constructors) {
    using FA = Either<int, double>;
    static_assert(is_same_other_type<FA, Either<int, bool>>);
    static_assert(is_same_other_type<const FA&, Tuple<const int&, bool>>);
    static_assert(!is_same_other_type<FA, Tuple<bool, double>>);
}

TEST(Internal_Meta_OtherType, rejects_unsupported_arities) {
    static_assert(HasOtherType<Either<int, double>>);
    static_assert(!HasOtherType<int>);
    static_assert(!HasOtherType<Tuple<>>);
    static_assert(!HasOtherType<StructFunctor<int>>);
    static_assert(!HasOtherType<Tuple<int, double, bool>>);
    static_assert(!is_other_type<int, int>);
    static_assert(!is_same_other_type<Either<int, double>, StructFunctor<int>>);
}
