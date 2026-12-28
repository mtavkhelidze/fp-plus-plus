/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>
#include <initializer_list>
#include <memory>
#include <type_traits>
#include <utility>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_Pure, trivial_int) {
    auto b = pure<StructWithPure>(42);
    static_assert(std::is_same_v<decltype(b), StructWithPure<int>>);
    EXPECT_EQ(extract(b), 42);
}

TEST(Kernel_Ops_Pure, converts_an_input_to_the_inline_type) {
    struct Sample {
        int value;

        operator int() const { return value; }
    };

    auto reading = StructWithPure<int>::pure(Sample{42});
    static_assert(std::same_as<decltype(reading), StructWithPure<int>>);
    EXPECT_EQ(extract(reading), 42);
}

TEST(Kernel_Ops_Pure, constructs_an_immovable_value_in_place) {
    struct Sample {
        int value;

        Sample(int x) : value(x) {}
        Sample(const Sample&) = delete;
        Sample(Sample&&) = delete;
    };

    auto sample = StructWithPure<Sample>::pure(42);
    static_assert(std::same_as<decltype(sample), StructWithPure<Sample>>);
    EXPECT_EQ(extract(sample).value, 42);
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
      {4, 5, 6},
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

TEST(Kernel_Ops_Pure, string_copies_characters_and_pointer_copies_the_address) {
    char text[] = "warm";
    const char* p = text;
    auto inferred = pure<StructWithPure>(p);
    auto pointer = StructWithPure<const char*>::pure(p);
    static_assert(std::same_as<decltype(inferred), StructWithPure<String>>);
    static_assert(std::same_as<decltype(pointer), StructWithPure<Ptr<char>>>);

    p = nullptr;
    text[0] = 'W';
    EXPECT_EQ(extract(inferred), "warm");
    EXPECT_EQ(extract(pointer), &text[0]);
    EXPECT_STREQ(extract(pointer), "Warm");
}

TEST(Kernel_Ops_Pure, moving_a_unique_pointer_transfers_ownership) {
    auto p = std::make_unique<int>(42);
    const auto* address = p.get();
    auto stored = pure<StructWithPure>(std::move(p));
    static_assert(std::same_as<decltype(stored), StructWithPure<Unique<int>>>);

    EXPECT_EQ(p, nullptr);
    EXPECT_EQ(extract(stored).get(), address);
}

TEST(Kernel_Ops_Pure, preserves_a_move_only_lambda) {
    auto add = [offset = std::make_unique<const int>(2)](int x) {
        return x + *offset;
    };
    auto stored = pure<StructWithPure>(std::move(add));
    static_assert(
      std::same_as<decltype(stored), StructWithPure<decltype(add)>>
    );
    EXPECT_EQ(extract(stored)(40), 42);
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
