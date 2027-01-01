/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_Fproduct, pairs_value_with_result) {
    auto twice = [](int x) -> int { return x * 2; };
    auto pair_with_double = fproduct(twice);
    auto result = pair_with_double(pure<Id>(42));
    static_assert(std::is_same_v<decltype(result), Id<Tuple<int, int>>>);
    EXPECT_EQ(extract(result), (Tuple{42, 84}));
    EXPECT_EQ(extract(pair_with_double(pure<Id>(3))), (Tuple{3, 6}));
}

TEST(Kernel_Ops_Fproduct, pairs_with_different_type) {
    auto show = [](int x) -> String { return std::to_string(x); };
    auto pair_with_text = fproduct(show);
    auto result = pair_with_text(pure<Id>(42));
    static_assert(std::is_same_v<decltype(result), Id<Tuple<int, String>>>);
    ASSERT_EQ(std::get<0>(extract(result)), 42);
    ASSERT_EQ(std::get<1>(extract(result)), "42");
}

TEST(Kernel_Ops_Fproduct, packs_text_like_fmap) {
    char text[] = "hello";
    auto label = [&text](int) -> const char* { return text; };
    auto mk_pair = [label](int a) { return Tuple{a, label(a)}; };
    auto pair_with_label = fproduct(label);
    auto pair_by_mapping = fmap(mk_pair);

    auto fa = pure<Id>(42);
    auto result = pair_with_label(fa);
    auto mapped = pair_by_mapping(fa);
    static_assert(std::is_same_v<decltype(result), Id<Tuple<int, String>>>);
    static_assert(std::is_same_v<decltype(result), decltype(mapped)>);
    text[0] = 'X';
    EXPECT_EQ(extract(result), extract(mapped));
    EXPECT_EQ(std::get<1>(extract(result)), "hello");
}
