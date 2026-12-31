/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;

// core — combines two containers with a curried binary function
TEST(Kernel_Ops_Map2, combines_two_containers) {
    auto fa = pure<Id>(10);
    auto fb = pure<Id>(32);
    auto result = map2([](int a) -> auto {
        return [a](int b) -> auto { return a + b; };
    })(fa)(fb);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    ASSERT_EQ(extract(result), 42);
}

// map2(f)(fa) is a reusable arrow F<B> → F<C>
TEST(Kernel_Ops_Map2, partial_application_is_reusable) {
    auto fa = pure<Id>(10);
    auto adder = zipWith([](int a) -> auto {
        return [a](int b) -> auto { return a + b; };
    });
    auto fa_adder = adder(fa);
    ASSERT_EQ(extract(fa_adder(pure<Id>(1))), 11);
    ASSERT_EQ(extract(fa_adder(pure<Id>(2))), 12);
}

TEST(Kernel_Ops_Map2, combines_different_types) {
    auto fa = pure<Id>(42);
    auto fb = pure<Id>(String("hello"));
    auto result = map2([](int a) -> auto {
        return [a](const String& b) -> auto { return b + std::to_string(a); };
    })(fa)(fb);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), "hello42");
}
