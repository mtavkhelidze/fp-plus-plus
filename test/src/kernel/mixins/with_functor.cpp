/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Mixins_WithFunctor, makes_functor_with_map) {
    static_assert(IsFunctor<StructFunctor>, "StructFunctor must be functor");
    static_assert(
      HasMap<StructFunctor<Unit>>, "StructFunctor<A> must have map"
    );
}

TEST(Kernel_Mixins_WithFunctor, map_is_callable) {
    auto val = pure<StructFunctor>(42);
    EXPECT_EQ(42, extract(val.map(identity)));
}

TEST(Kernel_Mixins_WithFunctor, as_is_callable) {
    auto val = pure<StructFunctor>(42);
    ASSERT_EQ(extract(val.as(String("hello"))), "hello");
}

TEST(Kernel_Mixins_WithFunctor, discard_is_callable) {
    auto val = pure<StructFunctor>(42);
    ASSERT_EQ(extract(val.discard()), whatever);
}

TEST(Kernel_Mixins_WithFunctor, fproduct_is_callable) {
    auto val = pure<StructFunctor>(42);
    auto result = val.fproduct([](int x) -> int { return x * 2; });
    static_assert(
      std::same_as<decltype(result), StructFunctor<Tuple<int, int>>>
    );
    ASSERT_EQ(std::get<0>(extract(result)), 42);
    ASSERT_EQ(std::get<1>(extract(result)), 84);
}
