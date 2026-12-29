/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::internal::meta::arrow;
using fp::test::StructFunctor;

// IsArrow :: A -> B

TEST(Internal_Meta_Arrow, accepts_unary_function) {
    static_assert(is_arrow<double (*)(int), int>);
    static_assert(is_arrow<decltype([](auto x) -> auto { return x; }), int>);
}

TEST(Internal_Meta_Arrow, rejects_wrong_argument_type) {
    static_assert(!is_arrow<int (*)(String), int>);
    static_assert(!is_arrow<int, int>);
}

TEST(Internal_Meta_Arrow, rejects_void_return) {
    static_assert(!is_arrow<void (*)(int), int>);
}

TEST(Internal_Meta_Arrow, accepts_container_as_argument) {
    using FA = StructFunctor<int>;
    static_assert(is_arrow<String (*)(const FA&), FA>);
}

TEST(Internal_Meta_Arrow, does_not_unwrap_argument) {
    static_assert(!is_arrow<String (*)(int), StructFunctor<int>>);
}

TEST(Internal_Meta_Arrow, supplies_a_const_lvalue) {
    static_assert(is_arrow<int (*)(const String&), String>);
    static_assert(!is_arrow<int (*)(String&), String>);
    static_assert(!is_arrow<int (*)(String&&), String>);
}

TEST(Internal_Meta_Arrow, leaves_argument_normalisation_to_the_caller) {
    using Fn = int (*)(const Array<int, 3>&);
    static_assert(!is_arrow<Fn, int[3]>);
    static_assert(is_arrow<Fn, cast<int[3]>>);
}

TEST(Internal_Meta_Arrow, checks_the_decayed_callable_for_void) {
    struct Fn {
        auto operator()(int) & -> int;
        void operator()(int) &&;
    };
    static_assert(!is_arrow<Fn&, int>);
}

// arrow_result

TEST(Internal_Meta_Arrow, selects_the_const_lvalue_overload) {
    struct Fn {
        auto operator()(const String&) const -> int;
        auto operator()(String&&) const -> double;
    };
    static_assert(std::is_same_v<arrow_result<Fn, String>, int>);
}

TEST(Internal_Meta_Arrow, deduces_the_result_of_the_decayed_callable) {
    struct Fn {
        void operator()(int) &;
        auto operator()(int) && -> double;
    };
    static_assert(is_arrow<Fn&, int>);
    static_assert(std::is_same_v<arrow_result<Fn&, int>, double>);
}

TEST(Internal_Meta_Arrow, preserves_the_exact_result_type) {
    using Ref = const String& (*)(int);
    using Text = const char* (*)(int);
    using Nested = StructFunctor<Vector<int>>;
    static_assert(std::is_same_v<arrow_result<Ref, int>, const String&>);
    static_assert(std::is_same_v<arrow_result<Text, int>, const char*>);
    static_assert(std::is_same_v<arrow_result<Nested (*)(int), int>, Nested>);
}

// IsSparrow :: A -> B -> C

TEST(Internal_Meta_Arrow, accepts_curried_function) {
    auto f = [](int) { return [](const String&) { return 1.0; }; };
    static_assert(is_sparrow<decltype(f), int, String>);
}

TEST(Internal_Meta_Arrow, rejects_non_callable_first_result) {
    static_assert(!is_sparrow<double (*)(int), int, String>);
}

TEST(Internal_Meta_Arrow, checks_both_curried_arguments) {
    using Second = double (*)(const String&);
    using Fn = Second (*)(int);
    static_assert(!is_sparrow<Fn, String, String>);
    static_assert(!is_sparrow<Fn, int, int>);
    using Consumes = double (*)(String&&);
    static_assert(!is_sparrow<Consumes (*)(int), int, String>);
}

TEST(Internal_Meta_Arrow, rejects_void_at_either_stage) {
    using Second = void (*)(String);
    static_assert(!is_sparrow<void (*)(int), int, String>);
    static_assert(!is_sparrow<Second (*)(int), int, String>);
}

TEST(Internal_Meta_Arrow, rejects_uncurried_binary_function) {
    static_assert(!is_sparrow<double (*)(int, String), int, String>);
}
