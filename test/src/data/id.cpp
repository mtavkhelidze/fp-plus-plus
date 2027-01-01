/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;

TEST(Data_Id, chains_the_default_instances) {
    auto inc = [](int x) -> int { return x + 1; };
    auto twice = pure<Id>([](int x) -> int { return x * 2; });
    auto show = [](int x) -> Id<String> { return pure<Id>(std::to_string(x)); };

    auto result = pure<Id>(20).map(inc).ap(twice).flatMap(show);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(result.extract(), "42");
}
