/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_Product, pairs_values_in_argument_order) {
    auto pair_with_nine = product(pure<Id>(9));
    auto result = pair_with_nine(pure<Id>(5));
    static_assert(std::is_same_v<decltype(result), Id<Tuple<int, int>>>);
    EXPECT_EQ(extract(result), (Tuple{9, 5}));
}

TEST(Kernel_Ops_Product, zip_pairs_different_types) {
    auto pair_with_text = zip(pure<Id>("nine"));
    auto result = pair_with_text(pure<Id>(5));
    static_assert(std::is_same_v<decltype(result), Id<Tuple<String, int>>>);
    EXPECT_EQ(extract(result), (Tuple{String("nine"), 5}));
}

TEST(Kernel_Ops_Product, the_second_argument_can_change_type) {
    auto pair_with_nine = product(pure<Id>(9));
    auto numbers = pair_with_nine(pure<Id>(5));
    auto named = pair_with_nine(pure<Id>("nine"));
    static_assert(std::is_same_v<decltype(named), Id<Tuple<int, String>>>);
    EXPECT_EQ(extract(numbers), (Tuple{9, 5}));
    EXPECT_EQ(extract(named), (Tuple{9, String("nine")}));
}
