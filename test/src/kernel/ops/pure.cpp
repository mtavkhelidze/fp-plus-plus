/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <initializer_list>
#include <memory>
#include <string_view>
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
    static_assert(std::is_same_v<decltype(reading), StructWithPure<int>>);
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
    static_assert(std::is_same_v<decltype(sample), StructWithPure<Sample>>);
    EXPECT_EQ(extract(sample).value, 42);
}

TEST(Kernel_Ops_Pure, unchanged_arrays_go_directly_into_storage) {
    struct Item {
        int copies = 0;
        int moves = 0;

        Item() = default;
        Item(const Item& x) : copies(x.copies + 1), moves(x.moves) {}
        Item(Item&& x) noexcept : copies(x.copies), moves(x.moves + 1) {}
    };

    Array<Item, 1> xs{};
    auto copied = pure<StructWithPure>(xs);
    auto moved = pure<StructWithPure>(std::move(xs));
    EXPECT_EQ(extract(copied)[0].copies, 1);
    EXPECT_EQ(extract(copied)[0].moves, 0);
    EXPECT_EQ(extract(moved)[0].copies, 0);
    EXPECT_EQ(extract(moved)[0].moves, 1);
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

TEST(Kernel_Ops_Pure, inferred_and_explicit_strings_own_their_characters) {
    char text[] = "warm";
    const char* p = text;
    auto inferred = pure<StructWithPure>(p);
    auto specified = StructWithPure<String>::pure(text);
    static_assert(std::is_same_v<decltype(inferred), StructWithPure<String>>);
    text[0] = 'W';
    EXPECT_EQ(extract(inferred), "warm");
    EXPECT_EQ(extract(specified), "warm");
}

TEST(Kernel_Ops_Pure, a_string_view_supplies_characters_for_an_owned_string) {
    char text[] = "northbound";
    const std::string_view view{text, 5};
    auto inferred = pure<StructWithPure>(view);
    auto specified = StructWithPure<String>::pure(view);
    static_assert(std::is_same_v<decltype(inferred), StructWithPure<String>>);
    text[0] = 'N';
    EXPECT_EQ(extract(inferred), "north");
    EXPECT_EQ(extract(specified), "north");
}

TEST(Kernel_Ops_Pure, lifts_a_null_c_string_as_empty_text) {
    const char* pointer = nullptr;
    auto text = pure<StructWithPure>(pointer);
    static_assert(std::is_same_v<decltype(text), StructWithPure<String>>);
    EXPECT_TRUE(extract(text).empty());
}

TEST(Kernel_Ops_Pure, packs_the_fields_of_an_existing_vector) {
    char text[] = "warm";
    using Input = Pair<int, const char*>;
    Vector<Input> input{
      Input{1, text   },
      Input{2, nullptr}
    };
    auto readings = pure<StructWithPure>(input);
    using Row = Pair<int, String>;
    static_assert(
      std::is_same_v<decltype(readings), StructWithPure<Vector<Row>>>
    );
    text[0] = 'X';
    ASSERT_EQ(extract(readings).size(), 2u);
    EXPECT_EQ(extract(readings)[0], (Row{1, "warm"}));
    EXPECT_EQ(extract(readings)[1], (Row{2, ""}));
}

TEST(Kernel_Ops_Pure, preserves_a_move_only_lambda) {
    auto add = [offset = std::make_unique<const int>(2)](int x) {
        return x + *offset;
    };
    auto stored = pure<StructWithPure>(std::move(add));
    static_assert(
      std::is_same_v<decltype(stored), StructWithPure<decltype(add)>>
    );
    EXPECT_EQ(extract(stored)(40), 42);
    auto copy = stored;
    EXPECT_EQ(&extract(copy), &extract(stored));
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

TEST(Kernel_Ops_Pure, const_input_gives_a_value_with_read_only_access) {
    const int x = 42;
    auto fa = pure<StructWithPure>(x);
    static_assert(std::is_same_v<decltype(fa), StructWithPure<int>>);
    static_assert(std::is_same_v<decltype(extract(fa)), const int&>);
    EXPECT_EQ(extract(fa), 42);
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
