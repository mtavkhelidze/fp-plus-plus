/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Kernel_Mixins_WithFunctor, method_syntax_is_optional) {
    static_assert(is_functor<NoMethods>);
    static_assert(!has_map<NoMethods<Unit>>);
    static_assert(has_map<Id<Unit>>);

    auto result = fmap(halve)(pure<NoMethods>(5));
    static_assert(std::is_same_v<decltype(result), NoMethods<double>>);
    EXPECT_EQ(extract(result), 2.5);
}

TEST(Kernel_Mixins_WithFunctor, map_requires_an_arrow_for_the_value_type) {
    struct Once {
        auto operator()(int) && -> int;
    };
    auto size = [](const String& s) { return s.size(); };
    static_assert(!has_map<Id<int>, Once>);
    static_assert(!has_map<Id<int>, decltype(size)>);
    static_assert(has_map<Id<String>, decltype(size)>);

    const auto fa = pure<Id>("north");
    auto result = fa.map(size);
    static_assert(std::is_same_v<decltype(result), Id<String::size_type>>);
    EXPECT_EQ(extract(result), extract(fmap(size)(fa)));
}

TEST(Kernel_Mixins_WithFunctor, derivatives_match_the_free_calls) {
    const auto fa = pure<Id>(42);

    EXPECT_EQ(extract(fa.as("done")), extract(as("done")(fa)));
    EXPECT_EQ(extract(fa.discard()), extract(discard(fa)));
    EXPECT_EQ(extract(fa.fproduct(halve)), extract(fproduct(halve)(fa)));
}
