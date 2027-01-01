/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_FlatMap, passes_the_stored_string_to_the_binder) {
    auto size = [](const auto& s) { return pure<Id>(s.size()); };
    auto measure = flatMap(size);
    EXPECT_EQ(extract(measure(pure<Id>("hello"))), 5u);
}

TEST(Kernel_Ops_FlatMap, keeps_a_single_context) {
    auto increment = [](int x) -> Id<int> { return pure<Id>(x + 1); };
    auto map_inc = fmap(increment);
    auto bind_inc = flatMap(increment);

    auto value = pure<Id>(41);
    auto nested = map_inc(value);
    auto result = bind_inc(value);
    static_assert(std::is_same_v<decltype(nested), Id<Id<int>>>);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(extract(nested)), 42);
    EXPECT_EQ(extract(result), 42);
}

TEST(Kernel_Ops_FlatMap, chains_computations_and_changes_value_type) {
    auto increment = [](int x) -> Id<int> { return pure<Id>(x + 1); };
    auto show = [](int x) -> Id<String> { return pure<Id>(std::to_string(x)); };
    auto show_next = pipe(flatMap(increment), flatMap(show));

    auto result = show_next(pure<Id>(41));
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "42");
    EXPECT_EQ(extract(show_next(pure<Id>(9))), "10");
}
