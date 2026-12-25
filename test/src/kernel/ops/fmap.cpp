/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>
#include <functional>
#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::test;

// core
TEST(Kernel_Ops_Fmap, returns_reusable_arrow) {
    auto arrow = fmap([](int x) { return x + 1; });
    auto fa = pure<StructWithPure>(42);
    ASSERT_EQ(extract(arrow(fa)), 43);
    ASSERT_EQ(extract(arrow(fa)), 43);  // reuse
}

// Type juggling

TEST(Kernel_Ops_Fmap, int_to_string) {
    auto fa = pure<StructWithPure>(99);
    auto result = fmap([](int x) { return std::to_string(x); })(fa);
    static_assert(std::is_same_v<decltype(result), StructWithPure<String>>);
    ASSERT_EQ(extract(result), "99");
}

// cast normalisation
TEST(Kernel_Ops_Fmap, checks_the_declared_pointer_type) {
    struct Read {
        auto operator()(int*) const -> int = delete;
        auto operator()(const int* p) const -> int { return *p; }
    };
    int value = 42;
    auto pointer = pure<StructFunctor>(&value);
    static_assert(kernel::traits::HasMap<decltype(pointer), Read>);
    static_assert(!kernel::traits::HasMap<StructFunctor<int*>, Read>);
    EXPECT_EQ(extract(fmap(Read{})(pointer)), 42);
}

TEST(Kernel_Ops_Fmap, selects_the_overload_for_the_stored_value) {
    struct Size {
        auto operator()(const String& s) const { return s.size(); }
        auto operator()(String&&) const -> void = delete;
    };

    auto text = pure<StructWithPure>("hello");
    auto result = fmap(Size{})(text);
    static_assert(
      std::same_as<decltype(result), StructWithPure<String::size_type>>
    );
    EXPECT_EQ(extract(result), 5u);
}

TEST(Kernel_Ops_Fmap, cstring_normalised_to_string) {
    auto fa = pure<StructWithPure>(42);
    auto result = fmap([](int) -> const char* { return "hello"; })(fa);
    static_assert(std::is_same_v<decltype(result), StructWithPure<String>>);
    ASSERT_EQ(extract(result), String("hello"));
}
TEST(Kernel_Ops_Fmap, int_to_double) {
    auto fa = pure<StructWithPure>(7);
    auto result = fmap([](int x) -> double { return x * 1.5; })(fa);
    ASSERT_DOUBLE_EQ(extract(result), 10.5);
}

TEST(Kernel_Ops_Fmap, string_to_int) {
    auto fa = pure<StructWithPure>(String{"hello"});
    auto result =
      fmap([](const String& s) { return static_cast<int>(s.size()); })(fa);
    ASSERT_EQ(extract(result), 5);
}

// call surface
static auto free_plus_one(int x) -> int { return x + 1; }

TEST(Kernel_Ops_Fmap, normal_function) {
    auto fa = pure<StructWithPure>(9);
    auto result = fmap(free_plus_one)(fa);
    ASSERT_EQ(extract(result), 10);
}

TEST(Kernel_Ops_Fmap, std_function) {
    std::function<int(int)> f = [](int x) -> int { return x * 3; };
    auto fa = pure<StructWithPure>(9);
    auto result = fmap(f)(fa);
    ASSERT_EQ(extract(result), 27);
}

TEST(Kernel_Ops_Fmap, generic_lambda) {
    auto fa = pure<StructWithPure>(4);
    auto result = fmap([](auto x) -> auto { return x * x; })(fa);
    ASSERT_EQ(extract(result), 16);
}

struct Square {
    auto operator()(int x) const -> int { return x * x; }
};

TEST(Kernel_Ops_Fmap, callable_struct) {
    auto f = Square{};
    auto fa = pure<StructWithPure>(4);
    auto result = fmap(f)(fa);
    ASSERT_EQ(extract(result), 16);
}
