/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;

TEST(Data_Id, stores_one_value) {
    static_assert(is_pointed<Id>);
    static_assert(is_copointed<Id>);

    auto fa = pure<Id>("north");
    static_assert(std::is_same_v<decltype(fa), Id<String>>);
    EXPECT_EQ(extract(fa), "north");
    EXPECT_EQ(&fa.extract(), &extract(fa));
}

TEST(Data_Id, uses_the_default_monad) {
    static_assert(is_monad<Id>);

    auto inc = [](int x) { return x + 1; };
    auto twice = pure<Id>([](int x) { return x * 2; });
    auto show = [](int x) { return pure<Id>(std::to_string(x)); };

    auto result = pure<Id>(20).map(inc).ap(twice).flatMap(show);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(result.extract(), "42");
}
