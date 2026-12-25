/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <initializer_list>
#include <type_traits>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_Pure, trivial_int) {
    auto b = pure<StructWithPure>(42);
    static_assert(std::is_same_v<decltype(b), StructWithPure<int>>);
    EXPECT_EQ(extract(b), 42);
}

TEST(Kernel_Ops_Pure, raw_pointers_are_read_only_after_extraction) {
    int value = 42;
    auto b = pure<StructWithPure>(&value);
    static_assert(std::is_same_v<decltype(b), StructWithPure<Ptr<int>>>);
    static_assert(std::is_same_v<decltype(extract(b)), const int* const&>);
    EXPECT_EQ(extract(b), &value);
}

TEST(Kernel_Ops_Pure, fixed_matrix_survives_storage_and_extraction) {
    int input[2][3] = {
      {1, 2, 3},
      {4, 5, 6}
    };
    auto b = pure<StructWithPure>(input);
    static_assert(
      std::is_same_v<decltype(b), StructWithPure<Matrix<int, 2, 3>>>
    );
    input[1][2] = 0;
    EXPECT_EQ(extract(b)[1][2], 6);
}

TEST(Kernel_Ops_Pure, initializer_lists_survive_storage_as_vectors) {
    auto b = pure<StructWithPure>(std::initializer_list{1, 2, 3});
    static_assert(std::is_same_v<decltype(b), StructWithPure<Vector<int>>>);
    EXPECT_EQ(extract(b), (Vector<int>{1, 2, 3}));
}

TEST(Kernel_Ops_Pure, explicit_pointer_type_preserves_the_declared_pointee) {
    int value = 42;
    auto b = StructWithPure<int*>::pure(&value);
    static_assert(std::is_same_v<decltype(b), StructWithPure<int*>>);
    static_assert(std::is_same_v<decltype(extract(b)), int* const&>);
    EXPECT_EQ(extract(b), &value);
}

TEST(Kernel_Ops_Pure, trivial_string) {
    String s = "hello";
    auto b = pure<StructWithPure>(s);
    static_assert(std::is_same_v<decltype(b), StructWithPure<String>>);
    EXPECT_EQ(extract(b), "hello");
}

TEST(Kernel_Ops_Pure, temp_string) {
    auto b = pure<StructWithPure>(String("world"));
    EXPECT_EQ(extract(b), "world");
}
TEST(Kernel_Ops_Pure, const_ref) {
    const int x = 42;
    auto b = pure<StructWithPure>(x);
    static_assert(std::is_same_v<decltype(b), StructWithPure<int>>);
    EXPECT_EQ(extract(b), 42);
}

TEST(Kernel_Ops_Pure, accepts_an_explicit_snapshot) {
    volatile int source = 42;
    const int snapshot = source;
    source = 0;
    const auto value = pure<StructWithPure>(snapshot);
    EXPECT_EQ(extract(value), 42);
}

TEST(Kernel_Ops_Pure, unit_value) {
    static_assert(std::is_same_v<decltype(fp::unit()), Unit>);
    static_assert(noexcept(fp::unit()));
    static_assert(fp::unit() == Unit{});
    auto b = pure<StructWithPure>(unit());
    static_assert(std::is_same_v<decltype(b), StructWithPure<Unit>>);
    EXPECT_EQ(extract(b), unit());
}

TEST(Kernel_Ops_Pure, string_literal) {
    auto b = pure<StructWithPure>("hello");
    static_assert(std::is_same_v<decltype(b), StructWithPure<String>>);
    EXPECT_EQ(extract(b), "hello");
}
