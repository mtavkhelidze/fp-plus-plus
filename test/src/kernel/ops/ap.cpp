/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_Ap, passes_the_stored_string_to_the_callable) {
    auto size = pure<Id>([](const auto& s) { return s.size(); });
    auto measure = ap(size);
    EXPECT_EQ(extract(measure(pure<Id>("hello"))), 5u);
}

TEST(Kernel_Ops_Ap, applies_wrapped_function_to_wrapped_value) {
    auto twice = [](int x) -> int { return x * 2; };
    auto wrapped = pure<Id>(twice);
    auto apply_twice = ap(wrapped);

    auto result = apply_twice(pure<Id>(21));
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    ASSERT_EQ(extract(result), 42);
}

TEST(Kernel_Ops_Ap, wrapped_function_is_reusable) {
    auto f_double = pure<Id>([](int x) { return x * 2; });
    auto twice = ap(f_double);
    EXPECT_EQ(extract(twice(pure<Id>(10))), 20);
    EXPECT_EQ(extract(twice(pure<Id>(21))), 42);
}

TEST(Kernel_Ops_Ap, changes_value_type) {
    auto show = pure<Id>([](int x) -> String { return std::to_string(x); });
    auto show_value = ap(show);
    auto result = show_value(pure<Id>(42));
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), "42");
}

TEST(Kernel_Ops_Ap, cstring_normalised_to_string) {
    auto greet = pure<Id>([](int) -> const char* { return "hello"; });
    auto say_hello = ap(greet);
    auto result = say_hello(pure<Id>(42));
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), String("hello"));
}

TEST(Kernel_Ops_Ap, combining_two_computations) {
    auto age_name_entry = [](int age) -> auto {
        return [age](const String& name) -> String {
            return name + " age: " + std::to_string(age);
        };
    };
    auto set_age = ap(pure<Id>(age_name_entry));
    auto with_age = set_age(pure<Id>(42));  // Id<String -> String>
    auto set_name = ap(with_age);

    auto result = set_name(pure<Id>("Alice"));
    ASSERT_EQ(extract(result), "Alice age: 42");
}
