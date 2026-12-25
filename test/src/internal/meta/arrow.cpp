/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>

using namespace fp;
using namespace fp::internal::meta::arrow;
using fp::test::StructFunctor;

// IsArrow :: A -> B

TEST(Internal_Meta_Arrow, accepts_unary_function) {
    static_assert(IsArrow<double (*)(int), int>);
    static_assert(IsArrow<decltype([](auto x) { return x; }), int>);
}

TEST(Internal_Meta_Arrow, rejects_wrong_argument_type) {
    static_assert(!IsArrow<int (*)(String), int>);
    static_assert(!IsArrow<int, int>);
}

TEST(Internal_Meta_Arrow, rejects_void_return) {
    static_assert(!IsArrow<void (*)(int), int>);
}

TEST(Internal_Meta_Arrow, accepts_container_as_argument) {
    using FA = StructFunctor<int>;
    static_assert(IsArrow<String (*)(const FA&), FA>);
}

TEST(Internal_Meta_Arrow, does_not_unwrap_argument) {
    static_assert(!IsArrow<String (*)(int), StructFunctor<int>>);
}

TEST(Internal_Meta_Arrow, supplies_a_const_lvalue) {
    static_assert(IsArrow<int (*)(const String&), String>);
    static_assert(!IsArrow<int (*)(String&), String>);
    static_assert(!IsArrow<int (*)(String&&), String>);
}

TEST(Internal_Meta_Arrow, leaves_argument_normalisation_to_the_caller) {
    using Fn = int (*)(const Array<int, 3>&);
    static_assert(!IsArrow<Fn, int[3]>);
    static_assert(IsArrow<Fn, cast<int[3]>>);
}

TEST(Internal_Meta_Arrow, checks_the_decayed_callable_for_void) {
    struct Fn {
        int operator()(int) &;
        void operator()(int) &&;
    };
    static_assert(!IsArrow<Fn&, int>);
}

// arrow_result

TEST(Internal_Meta_Arrow, selects_the_const_lvalue_overload) {
    struct Fn {
        int operator()(const String&) const;
        double operator()(String&&) const;
    };
    static_assert(std::same_as<arrow_result<Fn, String>, int>);
}

TEST(Internal_Meta_Arrow, deduces_the_result_of_the_decayed_callable) {
    struct Fn {
        void operator()(int) &;
        double operator()(int) &&;
    };
    static_assert(IsArrow<Fn&, int>);
    static_assert(std::same_as<arrow_result<Fn&, int>, double>);
}

TEST(Internal_Meta_Arrow, preserves_the_exact_result_type) {
    using Ref = const String& (*)(int);
    using Text = const char* (*)(int);
    using Nested = StructFunctor<Vector<int>>;
    static_assert(std::same_as<arrow_result<Ref, int>, const String&>);
    static_assert(std::same_as<arrow_result<Text, int>, const char*>);
    static_assert(std::same_as<arrow_result<Nested (*)(int), int>, Nested>);
}

// IsSparrow :: A -> B -> C

TEST(Internal_Meta_Arrow, accepts_curried_function) {
    auto f = [](int) { return [](const String&) { return 1.0; }; };
    static_assert(IsSparrow<decltype(f), int, String>);
}

TEST(Internal_Meta_Arrow, rejects_non_callable_first_result) {
    static_assert(!IsSparrow<double (*)(int), int, String>);
}

TEST(Internal_Meta_Arrow, checks_both_curried_arguments) {
    using Second = double (*)(const String&);
    using Fn = Second (*)(int);
    static_assert(!IsSparrow<Fn, String, String>);
    static_assert(!IsSparrow<Fn, int, int>);
    using Consumes = double (*)(String&&);
    static_assert(!IsSparrow<Consumes (*)(int), int, String>);
}

TEST(Internal_Meta_Arrow, rejects_void_at_either_stage) {
    using Second = void (*)(String);
    static_assert(!IsSparrow<void (*)(int), int, String>);
    static_assert(!IsSparrow<Second (*)(int), int, String>);
}

TEST(Internal_Meta_Arrow, rejects_uncurried_binary_function) {
    static_assert(!IsSparrow<double (*)(int, String), int, String>);
}
