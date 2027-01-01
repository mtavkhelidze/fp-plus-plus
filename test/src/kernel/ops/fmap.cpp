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

TEST(Kernel_Ops_Fmap, stores_the_label_as_an_owned_string) {
    auto mk_label = [](int c) -> const char* {
        return c <= 0 ? "freezing" : "warm";
    };
    auto apply_label = fmap(mk_label);

    auto reading = pure<Id>(-3);
    auto result = apply_label(reading);

    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "freezing");
    EXPECT_EQ(extract(apply_label(pure<Id>(15))), "warm");
}

TEST(Kernel_Ops_Fmap, one_function_accepts_different_contexts) {
    auto twice = [](int x) -> int { return 2 * x; };
    auto double_value = fmap(twice);

    auto local = double_value(pure<Id>(21));
    auto remote = double_value(right<int>(21));
    static_assert(std::is_same_v<decltype(local), Id<int>>);
    static_assert(std::is_same_v<decltype(remote), Either<int, int>>);
    EXPECT_EQ(extract(local), 42);
    ASSERT_TRUE(is_right(remote));
    EXPECT_EQ(remote.fold(identity, identity), 42);
}

TEST(Kernel_Ops_Fmap, captures_a_move_only_function_once_and_reuses_it) {
    auto add = [n = std::make_unique<int>(2)](int x) { return x + *n; };
    static_assert(!std::is_invocable_v<decltype(fmap), decltype(add)&>);
    auto add_to_value = fmap(std::move(add));
    auto result = add_to_value(pure<Id>(40));
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 42);
    EXPECT_EQ(extract(add_to_value(pure<Id>(1))), 3);
}

TEST(Kernel_Ops_Fmap, invokes_the_function_as_a_const_lvalue) {
    struct Fn {
        auto operator()(int /*unused*/) const& -> const char* { return "text"; }
        auto operator()(int) && -> const char* = delete;
    };

    auto as_text = fmap(Fn{});
    auto result = as_text(pure<Id>(42));
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "text");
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

TEST(Kernel_Ops_Fmap, int_to_string) {
    auto show = [](int x) -> String { return std::to_string(x); };
    auto show_value = fmap(show);
    auto result = show_value(pure<Id>(99));
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), "99");
}

TEST(Kernel_Ops_Fmap, identity_constructs_a_fresh_value) {
    auto copy_value = fmap(identity);
    auto a = pure<Id>("hello");
    auto b = copy_value(a);
    static_assert(std::is_same_v<decltype(b), Id<String>>);
    EXPECT_EQ(extract(a), extract(b));
    EXPECT_NE(&extract(a), &extract(b));
}

TEST(Kernel_Ops_Fmap, selects_the_overload_for_the_stored_value) {
    struct Size {
        auto operator()(const String& s) const { return s.size(); }
        auto operator()(String&&) const -> void = delete;
    };

    auto size = fmap(Size{});
    static_assert(!std::is_invocable_v<decltype(size), Id<int>>);
    auto result = size(pure<Id>("hello"));
    static_assert(std::is_same_v<decltype(result), Id<String::size_type>>);
    EXPECT_EQ(extract(result), 5u);
}

TEST(Kernel_Ops_Fmap, int_to_double) {
    auto scale = [](int x) -> double { return x * 1.5; };
    auto scale_value = fmap(scale);
    auto result = scale_value(pure<Id>(7));
    static_assert(std::is_same_v<decltype(result), Id<double>>);
    ASSERT_DOUBLE_EQ(extract(result), 10.5);
}

TEST(Kernel_Ops_Fmap, string_to_int) {
    auto length = [](const String& s) { return static_cast<int>(s.size()); };
    auto measure = fmap(length);
    auto result = measure(pure<Id>("hello"));
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    ASSERT_EQ(extract(result), 5);
}

// call surface
static auto free_plus_one(int x) -> int { return x + 1; }

TEST(Kernel_Ops_Fmap, normal_function) {
    auto increment = fmap(free_plus_one);
    auto result = increment(pure<Id>(9));
    ASSERT_EQ(extract(result), 10);
}

TEST(Kernel_Ops_Fmap, std_function) {
    std::function<int(int)> triple = [](int x) -> int { return x * 3; };
    auto triple_value = fmap(triple);
    auto result = triple_value(pure<Id>(9));
    ASSERT_EQ(extract(result), 27);
}

TEST(Kernel_Ops_Fmap, generic_lambda) {
    auto square = [](auto x) -> auto { return x * x; };
    auto square_value = fmap(square);
    auto result = square_value(pure<Id>(4));
    ASSERT_EQ(extract(result), 16);
}

struct Square {
    auto operator()(int x) const -> int { return x * x; }
};

TEST(Kernel_Ops_Fmap, callable_struct) {
    auto square_value = fmap(Square{});
    auto result = square_value(pure<Id>(4));
    ASSERT_EQ(extract(result), 16);
}
