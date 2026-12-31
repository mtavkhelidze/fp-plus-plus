/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_Discard, replaces_any_value_with_unit) {
    auto n = discard(pure<Id>(42));
    auto text = discard(pure<Id>("hello"));
    static_assert(std::is_same_v<decltype(n), Id<Unit>>);
    static_assert(std::is_same_v<decltype(text), Id<Unit>>);
    EXPECT_EQ(extract(n), unit());
    EXPECT_EQ(extract(text), unit());
}
