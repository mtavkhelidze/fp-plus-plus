/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_Ap, passes_the_stored_string_to_the_callable) {
    auto text = pure<StructPointed>("hello");
    auto size = pure<StructPointed>([](const auto& s) { return s.size(); });
    EXPECT_EQ(extract(ap(size)(text)), 5u);
}

// core behaviour — apply wrapped function to wrapped value
TEST(Kernel_Ops_Ap, applies_wrapped_function_to_wrapped_value) {
    auto f = [](int x) -> int { return x * 2; };
    auto ff = pure<StructPointed>(f);
    auto fa = pure<StructPointed>(21);
    auto result = ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), StructPointed<int>>);
    ASSERT_EQ(extract(result), 42);
}

// wrapped function is reusable — same ff, different fa
TEST(Kernel_Ops_Ap, wrapped_function_is_reusable) {
    auto f_double = pure<StructPointed>([](int x) { return x * 2; });
    ASSERT_EQ(extract(ap(f_double)(pure<StructPointed>(10))), 20);
    ASSERT_EQ(extract(ap(f_double)(pure<StructPointed>(21))), 42);
}

// type change — wrapped function changes value type
TEST(Kernel_Ops_Ap, changes_value_type) {
    auto ff =
      pure<StructPointed>([](int x) -> String { return std::to_string(x); });
    auto fa = pure<StructPointed>(42);
    auto result = ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), StructPointed<String>>);
    ASSERT_EQ(extract(result), "42");
}

// cast normalisation — function returns const char*, stored as String
TEST(Kernel_Ops_Ap, cstring_normalised_to_string) {
    auto ff = pure<StructPointed>([](int) -> const char* { return "hello"; });
    auto fa = pure<StructPointed>(42);
    auto result = ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), StructPointed<String>>);
    ASSERT_EQ(extract(result), String("hello"));
}

// ap(validateAge)(validateName) — both must succeed
TEST(Kernel_Ops_Ap, combining_two_computations) {
    auto age_name_entry = [](int age) -> auto {
        return [age](const String& name) -> String {
            return name + " age: " + std::to_string(age);
        };
    };
    auto lisfted_f = pure<StructPointed>(age_name_entry);
    auto age = pure<StructPointed>(42);
    auto with_age = ap(lisfted_f)(age);  // StructPointed<String→String>
    auto name = pure<StructPointed>(String("Alice"));
    auto result = ap(with_age)(name);
    ASSERT_EQ(extract(result), "Alice age: 42");
}
