/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>

using fp::data::Unit;
using fp::internal::meta::kleisli::is_kleisli_arrow;
using fp::test::F;

namespace {
template <typename A>
using Result = F<Unit, A>;

template <std::integral A>
struct Integer {};
}  // namespace

TEST(Internal_Meta_Kleisli, matches_result_constructor) {
    using Wrapped = auto (*)(Unit)->F<int>;
    using Plain = auto (*)(Unit)->int;
    using Other = auto (*)(Unit)->Integer<int>;

    static_assert(is_kleisli_arrow<F, Wrapped, Unit>);
    static_assert(!is_kleisli_arrow<F, Plain, Unit>);
    static_assert(!is_kleisli_arrow<F, Other, Unit>);
}

TEST(Internal_Meta_Kleisli, preserves_fixed_arguments) {
    using KeepsFirst = auto (*)(Unit)->F<Unit, int>;
    using ChangesFirst = auto (*)(Unit)->F<bool, int>;

    static_assert(is_kleisli_arrow<Result, KeepsFirst, Unit>);
    static_assert(!is_kleisli_arrow<Result, ChangesFirst, Unit>);
}

TEST(Internal_Meta_Kleisli, trait_handles_a_missing_arrow_result) {
    using NoResult = auto (*)(Unit)->void;

    static_assert(!is_kleisli_arrow<F, NoResult, Unit>);
}

TEST(Internal_Meta_Kleisli, does_not_require_input_context) {
    using Fn = auto (*)(Unit)->Integer<int>;

    static_assert(is_kleisli_arrow<Integer, Fn, Unit>);
}
