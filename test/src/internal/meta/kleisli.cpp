/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>

using fp::data::Unit;
using fp::internal::meta::kleisli::is_kleisli_arrow;
using fp::internal::meta::kleisli::IsKleisliArrow;

namespace {
template <typename... Args>
struct Pack {};

template <typename A>
using Result = Pack<Unit, A>;

template <std::integral A>
struct Integer {};
}  // namespace

TEST(Internal_Meta_Kleisli, matches_result_constructor) {
    using Wrapped = auto (*)(Unit)->Pack<int>;
    using Plain = auto (*)(Unit)->int;
    using Other = auto (*)(Unit)->Integer<int>;

    static_assert(IsKleisliArrow<Pack, Wrapped, Unit>);
    static_assert(!IsKleisliArrow<Pack, Plain, Unit>);
    static_assert(!IsKleisliArrow<Pack, Other, Unit>);
}

TEST(Internal_Meta_Kleisli, preserves_fixed_arguments) {
    using KeepsFirst = auto (*)(Unit)->Pack<Unit, int>;
    using ChangesFirst = auto (*)(Unit)->Pack<bool, int>;

    static_assert(IsKleisliArrow<Result, KeepsFirst, Unit>);
    static_assert(!IsKleisliArrow<Result, ChangesFirst, Unit>);
}

TEST(Internal_Meta_Kleisli, trait_handles_a_missing_arrow_result) {
    using NoResult = auto (*)(Unit)->void;

    static_assert(!is_kleisli_arrow<Pack, NoResult, Unit>);
}

TEST(Internal_Meta_Kleisli, does_not_require_input_context) {
    using Fn = auto (*)(Unit)->Integer<int>;

    static_assert(is_kleisli_arrow<Integer, Fn, Unit>);
    static_assert(IsKleisliArrow<Integer, Fn, Unit>);
}
