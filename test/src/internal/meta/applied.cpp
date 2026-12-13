/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

using namespace fp::data;
using namespace fp::internal::meta::applied;
using namespace fp::test;

namespace {
template <typename A, typename B = Unit>
struct WithDefault {};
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
