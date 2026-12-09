/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

using namespace fp;
using namespace fp::internal::meta::kleisli;
using namespace fp::test;

TEST(
  Internal_Meta_Kleisli, accepts_arrow_with_different_input_and_output_types
) {
    auto f = [](int) -> StructFunctor<String> {
        return {pure<StructFunctor>("test")};
    };
    static_assert(is_kleisli_arrow<StructFunctor, decltype(f), int>);
}

TEST(Internal_Meta_Kleisli, rejects_arrow_with_different_type_constructor) {
    auto f = [](int) -> StructApplicative<String> {
        return {pure<StructApplicative>("test")};
    };
    static_assert(!is_kleisli_arrow<StructFunctor, decltype(f), int>);
}
