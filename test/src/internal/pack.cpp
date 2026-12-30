/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <initializer_list>
#include <memory>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

using namespace fp;

TEST(fp_pack, returns_an_independent_value) {
    int n = 42;
    static_assert(std::is_same_v<decltype(pack(n)), int>);
    auto value = pack(n);
    n = 0;
    EXPECT_EQ(value, 42);
}

TEST(fp_pack, drops_const_from_the_input) {
    const int n = 42;
    static_assert(std::is_same_v<decltype(pack(n)), int>);
    EXPECT_EQ(pack(n), 42);
}

TEST(fp_pack, packs_a_null_c_string_as_empty_text) {
    const char* text = nullptr;
    static_assert(std::is_same_v<decltype(pack(text)), String>);
    EXPECT_TRUE(pack(text).empty());
}

TEST(fp_pack, character_buffers_stop_at_the_first_null_or_bound) {
    char text[] = "abc\0xyz";
    const char (&unknown)[] = text;
    const char* pointer = text;
    char full[3] = {'a', 'b', 'c'};
    auto value = pack(full);
    static_assert(std::is_same_v<decltype(value), String>);
    full[0] = 'X';
    EXPECT_EQ(value, "abc");
    EXPECT_EQ(pack(text), "abc");
    EXPECT_EQ(pack(unknown), "abc");
    EXPECT_EQ(pack(pointer), "abc");
}

TEST(fp_pack, native_rows_become_strings_and_standard_arrays_keep_characters) {
    char rows[2][3] = {
      {'a', 'b',  'c'},
      {'d', '\0', 'e'},
    };
    auto words = pack(rows);
    auto letters = pack(Array<char, 3>{'d', '\0', 'e'});
    static_assert(std::is_same_v<decltype(words), Array<String, 2>>);
    static_assert(std::is_same_v<decltype(letters), Array<char, 3>>);
    rows[0][0] = 'X';
    EXPECT_EQ(words, (Array<String, 2>{"abc", "d"}));
    EXPECT_EQ(letters[2], 'e');
}

TEST(fp_pack, string_views_keep_their_length_and_embedded_nulls) {
    const std::string_view text{"a\0bc", 3};
    auto words = pack(Vector<std::string_view>{text, {}});
    static_assert(std::is_same_v<decltype(words), Vector<String>>);
    const Vector<String> expected{
      String{"a\0b", 3},
      "",
    };
    EXPECT_EQ(words, expected);
}

TEST(fp_pack, a_native_matrix_keeps_its_dimensions_and_values) {
    int xs[2][3] = {
      {1, 2, 3},
      {4, 5, 6},
    };
    auto matrix = pack(xs);
    static_assert(std::is_same_v<decltype(matrix), Matrix<int, 2, 3>>);
    xs[1][2] = 0;
    EXPECT_EQ(matrix[0], (Array<int, 3>{1, 2, 3}));
    EXPECT_EQ(matrix[1], (Array<int, 3>{4, 5, 6}));
}

TEST(fp_pack, vectors_outlive_their_initializer_lists) {
    auto rows = [] {
        using Row = std::initializer_list<int>;
        const std::initializer_list<Row> input{
          {1, 2},
          {},
          {3}
        };
        return pack(input);
    }();
    static_assert(std::is_same_v<decltype(rows), Vector<Vector<int>>>);
    ASSERT_EQ(rows.size(), 3u);
    EXPECT_EQ(rows[0], (Vector<int>{1, 2}));
    EXPECT_TRUE(rows[1].empty());
    EXPECT_EQ(rows[2], Vector<int>{3});
}

TEST(fp_pack, tuple_fields_own_the_number_and_the_characters) {
    int n = 10;
    char name[] = "Misha";
    Tuple<int&, const char*> input{n, name};
    auto entry = pack(input);
    static_assert(std::is_same_v<decltype(entry), Tuple<int, String>>);
    n = 0;
    name[0] = 'X';
    EXPECT_EQ(entry, (Tuple<int, String>{10, "Misha"}));
}

TEST(fp_pack, vectors_pack_nested_pairs_and_arrays) {
    char text[] = "warm";
    using Input = Pair<int, Array<const char*, 2>>;
    Vector<Input> input{
      Input{42, {text, nullptr}}
    };
    auto rows = pack(input);
    using Row = Pair<int, Array<String, 2>>;
    static_assert(std::is_same_v<decltype(rows), Vector<Row>>);
    text[0] = 'X';
    ASSERT_EQ(rows.size(), 1u);
    const Row expected{
      42, {"warm", ""}
    };
    EXPECT_EQ(rows.front(), expected);
}

TEST(fp_pack, an_unchanged_vector_moves_its_buffer) {
    Vector<int> input{1, 2, 3};
    const auto* buffer = input.data();
    auto output = pack(std::move(input));
    static_assert(std::is_same_v<decltype(output), Vector<int>>);
    EXPECT_EQ(output.data(), buffer);
}

TEST(fp_pack, moving_a_tuple_converts_text_and_preserves_a_move_only_lambda) {
    auto answer = [x = std::make_unique<int>(42)] { return *x; };
    auto input = Tuple{std::move(answer), "answer"};
    constexpr auto accepts = []<typename T>(T&& x) {
        return requires { fp::pack(std::forward<T>(x)); };
    };
    static_assert(!accepts(input));
    static_assert(accepts(std::move(input)));
    auto result = pack(std::move(input));
    static_assert(
      std::is_same_v<decltype(result), Tuple<decltype(answer), String>>
    );
    EXPECT_EQ(std::get<0>(result)(), 42);
    EXPECT_EQ(std::get<1>(result), "answer");
}

static auto increment(int x) noexcept -> int { return x + 1; }

TEST(fp_pack, functions_keep_their_signature_and_address) {
    auto fn = pack(increment);
    static_assert(std::is_same_v<decltype(fn), int (*)(int) noexcept>);
    EXPECT_EQ(fn, &increment);
    EXPECT_EQ(fn(41), 42);
}

TEST(fp_pack, lambdas_keep_their_captures_and_generic_calls) {
    auto add = [offset = 2](auto x) { return x + offset; };
    auto fn = pack(add);
    static_assert(std::is_same_v<decltype(fn), decltype(add)>);
    EXPECT_EQ(fn(40), 42);
    EXPECT_EQ(fn(0.5), 2.5);
}
