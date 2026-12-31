/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <initializer_list>
#include <memory>
#include <string_view>
#include <type_traits>
#include <utility>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_Pure, rejects_inputs_that_cannot_be_packed) {
    constexpr auto accepts = []<typename T>(T& x) {
        return requires { pure<Id>(x); };
    };

    MoveOnly value;
    volatile int source = 42;
    static_assert(!accepts(value));
    static_assert(!accepts(source));

    auto fa = pure<Id>(std::move(value));
    static_assert(std::is_same_v<decltype(fa), Id<MoveOnly>>);
}

TEST(Kernel_Ops_Pure, the_argument_determines_the_value_type) {
    auto n = pure<Id>(42);
    auto d = pure<Id>(static_cast<double>(42));
    static_assert(std::is_same_v<decltype(n), Id<int>>);
    static_assert(std::is_same_v<decltype(d), Id<double>>);
    EXPECT_EQ(extract(n), 42);
    EXPECT_EQ(extract(d), 42.0);
}

TEST(Kernel_Ops_Pure, preserves_a_value_with_an_implicit_conversion) {
    struct Sample {
        int value;

        operator int() const { return value; }
    };

    auto reading = pure<Id>(Sample{42});
    static_assert(std::is_same_v<decltype(reading), Id<Sample>>);
    EXPECT_EQ(extract(reading).value, 42);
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
    auto copied = pure<Id>(xs);
    auto moved = pure<Id>(std::move(xs));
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
    auto b = pure<Id>(input);
    static_assert(std::is_same_v<decltype(b), Id<Matrix<int, 2, 3>>>);
    input[1][2] = 0;
    EXPECT_EQ(extract(b)[1][2], 6);
}

TEST(Kernel_Ops_Pure, initializer_lists_survive_storage_as_vectors) {
    auto b = pure<Id>(std::initializer_list{1, 2, 3});
    static_assert(std::is_same_v<decltype(b), Id<Vector<int>>>);
    EXPECT_EQ(extract(b), (Vector<int>{1, 2, 3}));
}

TEST(Kernel_Ops_Pure, c_strings_are_copied_into_owned_strings) {
    char text[] = "warm";
    const char* p = text;
    auto inferred = pure<Id>(p);
    auto from_array = pure<Id>(text);
    static_assert(std::is_same_v<decltype(inferred), Id<String>>);
    text[0] = 'W';
    EXPECT_EQ(extract(inferred), "warm");
    EXPECT_EQ(extract(from_array), "warm");
}

TEST(Kernel_Ops_Pure, a_string_view_supplies_characters_for_an_owned_string) {
    char text[] = "northbound";
    const std::string_view view{text, 5};
    auto inferred = pure<Id>(view);
    static_assert(std::is_same_v<decltype(inferred), Id<String>>);
    text[0] = 'N';
    EXPECT_EQ(extract(inferred), "north");
}

TEST(Kernel_Ops_Pure, lifts_a_null_c_string_as_empty_text) {
    const char* pointer = nullptr;
    auto text = pure<Id>(pointer);
    static_assert(std::is_same_v<decltype(text), Id<String>>);
    EXPECT_TRUE(extract(text).empty());
}

TEST(Kernel_Ops_Pure, packs_the_fields_of_an_existing_vector) {
    char text[] = "warm";
    using Input = Pair<int, const char*>;
    Vector<Input> input{
      Input{1, text   },
      Input{2, nullptr}
    };
    auto readings = pure<Id>(input);
    using Row = Pair<int, String>;
    static_assert(std::is_same_v<decltype(readings), Id<Vector<Row>>>);
    text[0] = 'X';
    ASSERT_EQ(extract(readings).size(), 2u);
    EXPECT_EQ(extract(readings)[0], (Row{1, "warm"}));
    EXPECT_EQ(extract(readings)[1], (Row{2, ""}));
}

TEST(Kernel_Ops_Pure, preserves_a_move_only_lambda) {
    auto add = [offset = std::make_unique<const int>(2)](int x) {
        return x + *offset;
    };
    auto stored = pure<Id>(std::move(add));
    static_assert(std::is_same_v<decltype(stored), Id<decltype(add)>>);
    EXPECT_EQ(extract(stored)(40), 42);
    auto copy = stored;
    EXPECT_EQ(&extract(copy), &extract(stored));
}

TEST(Kernel_Ops_Pure, owns_strings_from_lvalues_and_temporaries) {
    String s = "hello";
    auto copied = pure<Id>(s);
    auto moved = pure<Id>(String("world"));
    static_assert(std::is_same_v<decltype(copied), Id<String>>);
    static_assert(std::is_same_v<decltype(moved), Id<String>>);
    s.clear();
    EXPECT_EQ(extract(copied), "hello");
    EXPECT_EQ(extract(moved), "world");
}

TEST(Kernel_Ops_Pure, const_input_gives_a_value_with_read_only_access) {
    const int x = 42;
    auto fa = pure<Id>(x);
    static_assert(std::is_same_v<decltype(fa), Id<int>>);
    static_assert(std::is_same_v<decltype(extract(fa)), const int&>);
    EXPECT_EQ(extract(fa), 42);
}

TEST(Kernel_Ops_Pure, accepts_an_explicit_snapshot) {
    volatile int source = 42;
    const int snapshot = source;
    source = 0;
    const auto value = pure<Id>(snapshot);
    EXPECT_EQ(extract(value), 42);
}

TEST(Kernel_Ops_Pure, unit_value) {
    static_assert(std::is_same_v<decltype(fp::unit()), Unit>);
    static_assert(noexcept(fp::unit()));
    static_assert(fp::unit() == Unit{});
    auto b = pure<Id>(unit());
    static_assert(std::is_same_v<decltype(b), Id<Unit>>);
    EXPECT_EQ(extract(b), unit());
}

TEST(Kernel_Ops_Pure, string_literal) {
    auto b = pure<Id>("hello");
    static_assert(std::is_same_v<decltype(b), Id<String>>);
    EXPECT_EQ(extract(b), "hello");
}
