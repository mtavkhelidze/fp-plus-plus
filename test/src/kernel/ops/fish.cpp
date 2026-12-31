/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_Fish, composes_two_lifter_functions) {
    auto ffn = lift<Id>(triple);
    EXPECT_EQ(extract(ffn(2)), 2 * 3);
    auto ffg = lift<Id>(square);
    EXPECT_EQ(extract(ffg(2)), 2 * 2);
    auto fished = fish(ffn)(ffg);
    auto result = fished(2);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 36);
}
