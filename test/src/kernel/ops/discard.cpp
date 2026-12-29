/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_Discard, replaces_value_with_unit) {
    auto fa = pure<StructWithPure>(42);
    auto result = discard(fa);
    static_assert(std::is_same_v<decltype(result), StructWithPure<Unit>>);
    ASSERT_EQ(extract(result), unit());
}

// works over any F<A>
TEST(Kernel_Ops_Discard, works_over_any_value_type) {
    auto fa = pure<StructWithPure>(42);
    auto fb = pure<StructWithPure>(String("hello"));
    static_assert(std::is_same_v<decltype(discard(fa)), StructWithPure<Unit>>);
    static_assert(std::is_same_v<decltype(discard(fb)), StructWithPure<Unit>>);
    ASSERT_EQ(extract(discard(fa)), unit());
    ASSERT_EQ(extract(discard(fb)), unit());
}
