/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Kernel_Mixins_WithMonad, makes_a_monad_with_flat_map) {
    static_assert(is_monad<StructMonad>, "StructMonad must be a monad");
    static_assert(
      has_flat_map<StructMonad<Unit>>, "StructMonad<A> must have flatMap"
    );
    static_assert(
      !has_flat_map<StructApplicative<Unit>>,
      "StructApplicative<A> must not have flatMap"
    );
}

TEST(Kernel_Mixins_WithMonad_FlatMap, is_callable_and_changes_value_type) {
    auto value = pure<StructMonad>(41);
    auto to_string = [](int x) -> StructMonad<String> {
        return pure<StructMonad>(std::to_string(x));
    };

    auto result = value.flatMap(to_string);
    static_assert(std::is_same_v<decltype(result), StructMonad<String>>);
    EXPECT_EQ(extract(result), "41");
}
