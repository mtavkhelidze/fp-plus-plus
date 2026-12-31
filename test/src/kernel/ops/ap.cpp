/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_Ap, passes_the_stored_string_to_the_callable) {
    auto text = pure<Id>("hello");
    auto size = pure<Id>([](const auto& s) { return s.size(); });
    EXPECT_EQ(extract(ap(size)(text)), 5u);
}

// core behaviour — apply wrapped function to wrapped value
TEST(Kernel_Ops_Ap, applies_wrapped_function_to_wrapped_value) {
    auto f = [](int x) -> int { return x * 2; };
    auto ff = pure<Id>(f);
    auto fa = pure<Id>(21);
    auto result = ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    ASSERT_EQ(extract(result), 42);
}

// wrapped function is reusable — same ff, different fa
TEST(Kernel_Ops_Ap, wrapped_function_is_reusable) {
    auto f_double = pure<Id>([](int x) { return x * 2; });
    auto twice = ap(f_double);
    EXPECT_EQ(extract(twice(pure<Id>(10))), 20);
    EXPECT_EQ(extract(twice(pure<Id>(21))), 42);
}

// type change — wrapped function changes value type
TEST(Kernel_Ops_Ap, changes_value_type) {
    auto ff = pure<Id>([](int x) -> String { return std::to_string(x); });
    auto fa = pure<Id>(42);
    auto result = ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), "42");
}

// cast normalisation — function returns const char*, stored as String
TEST(Kernel_Ops_Ap, cstring_normalised_to_string) {
    auto ff = pure<Id>([](int) -> const char* { return "hello"; });
    auto fa = pure<Id>(42);
    auto result = ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), String("hello"));
}

TEST(Kernel_Ops_Ap, combining_two_computations) {
    auto age_name_entry = [](int age) -> auto {
        return [age](const String& name) -> String {
            return name + " age: " + std::to_string(age);
        };
    };
    auto lifted = pure<Id>(age_name_entry);
    auto age = pure<Id>(42);
    auto with_age = ap(lifted)(age);  // Id<String→String>
    auto name = pure<Id>(String("Alice"));
    auto result = ap(with_age)(name);
    ASSERT_EQ(extract(result), "Alice age: 42");
}
