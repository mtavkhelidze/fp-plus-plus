/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>

using namespace fp;
using fp::internal::meta::is_same_f;
using fp::internal::meta::rebind;
using namespace fp::test;

namespace {
template <typename A>
struct gStructA {};

template <typename B>
struct StructB {};

template <typename FA>
concept CanRebind = requires { typename rebind<FA, double>; };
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

TEST(Internal_Meta_Rebind, requires_exactly_one_type_argument) {
    static_assert(CanRebind<StructA<int>>);
    static_assert(!CanRebind<int>);
    static_assert(!CanRebind<Tuple<>>);
    static_assert(!CanRebind<Either<int, double>>);
    static_assert(!CanRebind<Tuple<int, double, bool>>);
}

TEST(Internal_Meta_Rebind, is_same_f_generic_struct) {
    static_assert(is_same_f<StructA<int>, StructA<String>>);
    static_assert(!is_same_f<StructA<int>, StructB<int>>);
    static_assert(is_same_f<StructA<int>, StructA<int>>);  // trivially same
}

TEST(Internal_Meta_Rebind, is_same_f_mixedin_struct) {
    static_assert(is_same_f<StructWithPure<int>, StructWithPure<String>>);
    static_assert(!is_same_f<StructWithPure<int>, StructFunctor<int>>);
}
