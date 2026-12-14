/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>

using namespace fp;
using fp::internal::meta::is_same_F;
using fp::internal::meta::rebind;
using namespace fp::test;

namespace {
template <typename A>
struct StructA {};

template <typename B>
struct StructB {};

template <typename FA, typename... Args>
concept CanRebind = requires { typename rebind<FA, Args...>; };
}  // namespace

TEST(Internal_Meta_Rebind, preserves_the_outer_constructor) {
    static_assert(std::same_as<rebind<StructA<int>, double>, StructA<double>>);
    static_assert(std::same_as<
                  rebind<StructFunctor<StructA<int>>, StructB<double>>,
                  StructFunctor<StructB<double>>>);
}

TEST(Internal_Meta_Rebind, decays_source_and_replacement) {
    using FA = StructA<int>;
    static_assert(
      std::same_as<rebind<const FA&, volatile double&&>, StructA<double>>
    );
    static_assert(std::same_as<rebind<FA, int[3]>, StructA<int*>>);
    static_assert(
      std::same_as<rebind<FA, int(double)>, StructA<int (*)(double)>>
    );
}

TEST(Internal_Meta_Rebind, rebinds_a_single_element_tuple) {
    static_assert(std::same_as<rebind<Tuple<int>, double>, Tuple<double>>);
}

TEST(Internal_Meta_Rebind, replaces_both_arguments_in_order) {
    using FA = Either<int, double>;
    using Result = rebind<const FA&, const String&, volatile bool&&>;
    static_assert(std::same_as<Result, Either<String, bool>>);
}

TEST(Internal_Meta_Rebind, replaces_all_arguments_of_a_tuple) {
    using FA = Tuple<int, double, bool>;
    using Result = rebind<FA, bool, StructA<int>, const double&>;
    static_assert(std::same_as<Result, Tuple<bool, StructA<int>, double>>);
}

TEST(Internal_Meta_Rebind, requires_matching_nonzero_arity) {
    static_assert(!CanRebind<int>);
    static_assert(!CanRebind<int, double>);
    static_assert(!CanRebind<Tuple<>>);
    static_assert(!CanRebind<Tuple<>, double>);
    static_assert(!CanRebind<StructA<int>>);
    static_assert(CanRebind<StructA<int>, double>);
    static_assert(!CanRebind<StructA<int>, double, bool>);
    static_assert(!CanRebind<Either<int, double>, bool>);
    static_assert(CanRebind<Either<int, double>, bool, int>);
    static_assert(!CanRebind<Either<int, double>, bool, int, double>);
    static_assert(!CanRebind<Tuple<int, double, bool>, double>);
}

TEST(Internal_Meta_Rebind, is_same_F_generic_struct) {
    static_assert(is_same_F<StructA<int>, StructA<String>>);
    static_assert(!is_same_F<StructA<int>, StructB<int>>);
    static_assert(is_same_F<StructA<int>, StructA<int>>);  // trivially same
}

TEST(Internal_Meta_Rebind, is_same_F_mixedin_struct) {
    static_assert(is_same_F<StructWithPure<int>, StructWithPure<String>>);
    static_assert(!is_same_F<StructWithPure<int>, StructFunctor<int>>);
}

TEST(Internal_Meta_Rebind, is_same_F_ignores_both_arguments_of_either) {
    using FA = Either<String, int>;
    using FB = Either<double, int>;
    static_assert(is_same_F<FA, FB>);
    static_assert(is_same_F<FA, Either<double, bool>>);
    static_assert(!is_same_F<FA, Tuple<String, int>>);
    static_assert(!is_same_F<StructA<int>, FA>);
}

TEST(Internal_Meta_Rebind, is_same_F_compares_only_the_outer_constructor) {
    using FA = StructA<StructB<int>>;
    static_assert(is_same_F<const FA&, volatile StructA<double>&&>);
    static_assert(!is_same_F<FA, StructB<int>>);
    static_assert(is_same_F<Tuple<int>, Tuple<bool, int, double>>);
    static_assert(is_same_F<Tuple<>, Tuple<int>>);
}

TEST(Internal_Meta_Rebind, is_same_F_rejects_plain_types) {
    static_assert(!is_same_F<int, int>);
    static_assert(!is_same_F<int, double>);
    static_assert(!is_same_F<int, StructA<int>>);
    static_assert(!is_same_F<StructA<int>, int>);
}
