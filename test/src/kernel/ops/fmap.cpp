/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

using namespace fp;

TEST(Kernel_Ops_Fmap, captures_a_move_only_function_once_and_reuses_it) {
    auto add = [n = std::make_unique<int>(2)](int x) { return x + *n; };
    static_assert(!std::is_invocable_v<decltype(fmap), decltype(add)&>);
    auto mapped = fmap(std::move(add));
    auto result = mapped(pure<Id>(40));
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 42);
    EXPECT_EQ(extract(mapped(pure<Id>(1))), 3);
}

TEST(Kernel_Ops_Fmap, invokes_the_function_as_a_const_lvalue) {
    struct Fn {
        auto operator()(int /*unused*/) const& -> const char* { return "text"; }
        auto operator()(int) && -> const char* = delete;
    };

    auto fa = pure<Id>(42);
    auto mapped = fmap(Fn{})(fa);
    static_assert(std::is_same_v<decltype(mapped), Id<String>>);
    EXPECT_EQ(extract(mapped), "text");
}

TEST(Kernel_Ops_Fmap, rejects_invalid_calls_before_dispatch) {
    struct Once {
        auto operator()(int) && -> int;
    };

    using FA = Id<int>;
    static_assert(!std::is_invocable_v<decltype(fmap(Once{})), FA>);
    static_assert(!std::is_invocable_v<decltype(fmap([](int) {})), FA>);
    auto ptr = fmap([](const int& x) { return &x; });
    static_assert(!std::is_invocable_v<decltype(ptr), FA>);
    static_assert(!std::is_invocable_v<decltype(ptr), Either<String, int>>);
}

// Type juggling

TEST(Kernel_Ops_Fmap, int_to_string) {
    auto fa = pure<Id>(99);
    auto result = fmap([](int x) { return std::to_string(x); })(fa);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), "99");
}

TEST(Kernel_Ops_Fmap, identity_constructs_a_fresh_value) {
    auto a = pure<Id>("hello");
    auto b = fmap(identity)(a);
    static_assert(std::is_same_v<decltype(b), Id<String>>);
    EXPECT_EQ(extract(a), extract(b));
    EXPECT_NE(&extract(a), &extract(b));
}

TEST(Kernel_Ops_Fmap, selects_the_overload_for_the_stored_value) {
    struct Size {
        auto operator()(const String& s) const { return s.size(); }
        auto operator()(String&&) const -> void = delete;
    };

    auto text = pure<Id>("hello");
    auto size = fmap(Size{});
    static_assert(!std::is_invocable_v<decltype(size), Id<int>>);
    auto result = size(text);
    static_assert(std::is_same_v<decltype(result), Id<String::size_type>>);
    EXPECT_EQ(extract(result), 5u);
}

TEST(Kernel_Ops_Fmap, cstring_normalised_to_string) {
    auto fa = pure<Id>(42);
    auto result = fmap([](int) -> const char* { return "hello"; })(fa);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), String("hello"));
}

TEST(Kernel_Ops_Fmap, int_to_double) {
    auto fa = pure<Id>(7);
    auto result = fmap([](int x) -> double { return x * 1.5; })(fa);
    static_assert(std::is_same_v<decltype(result), Id<double>>);
    ASSERT_DOUBLE_EQ(extract(result), 10.5);
}

TEST(Kernel_Ops_Fmap, string_to_int) {
    auto fa = pure<Id>(String{"hello"});
    auto result =
      fmap([](const String& s) { return static_cast<int>(s.size()); })(fa);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    ASSERT_EQ(extract(result), 5);
}

// call surface
static auto free_plus_one(int x) -> int { return x + 1; }

TEST(Kernel_Ops_Fmap, normal_function) {
    auto fa = pure<Id>(9);
    auto result = fmap(free_plus_one)(fa);
    ASSERT_EQ(extract(result), 10);
}

TEST(Kernel_Ops_Fmap, std_function) {
    std::function<int(int)> f = [](int x) -> int { return x * 3; };
    auto fa = pure<Id>(9);
    auto result = fmap(f)(fa);
    ASSERT_EQ(extract(result), 27);
}

TEST(Kernel_Ops_Fmap, generic_lambda) {
    auto fa = pure<Id>(4);
    auto result = fmap([](auto x) -> auto { return x * x; })(fa);
    ASSERT_EQ(extract(result), 16);
}

struct Square {
    auto operator()(int x) const -> int { return x * x; }
};

TEST(Kernel_Ops_Fmap, callable_struct) {
    auto f = Square{};
    auto fa = pure<Id>(4);
    auto result = fmap(f)(fa);
    ASSERT_EQ(extract(result), 16);
}
