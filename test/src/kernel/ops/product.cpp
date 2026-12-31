/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_Product, pairs_values_in_argument_order) {
    auto result = product(pure<Id>(9))(pure<Id>(5));
    static_assert(std::is_same_v<decltype(result), Id<Tuple<int, int>>>);
    EXPECT_EQ(extract(result), (Tuple{9, 5}));
}

TEST(Kernel_Ops_Product, zip_pairs_different_types) {
    auto result = zip(pure<Id>("nine"))(pure<Id>(5));
    static_assert(std::is_same_v<decltype(result), Id<Tuple<String, int>>>);
    EXPECT_EQ(extract(result), (Tuple{String("nine"), 5}));
}

TEST(Kernel_Ops_Product, is_reusable) {
    auto pairWithNine = product(pure<Id>(9));
    EXPECT_EQ(extract(pairWithNine(pure<Id>(9))), (Tuple{9, 9}));
    EXPECT_EQ(extract(pairWithNine(pure<Id>(5))), (Tuple{9, 5}));
}
