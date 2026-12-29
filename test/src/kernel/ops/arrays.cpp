/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <initializer_list>
#include <memory>
#include <type_traits>
#include <utility>

using namespace fp;

TEST(Kernel_Ops_ToArray, native_rows_keep_their_bounds_and_values) {
    constexpr int xs[2][3] = {
      {1, 2, 3},
      {4, 5, 6}
    };
    static_assert(std::is_same_v<decltype(toArray(xs)), Matrix<int, 2, 3>>);
    static_assert(toArray(xs)[1][2] == 6);
}

TEST(Kernel_Ops_ToArray, standard_arrays_return_independent_values) {
    Array<int, 2> xs{1, 2};
    static_assert(std::is_same_v<decltype(toArray(xs)), Array<int, 2>>);
    const auto copy = toArray(xs);
    xs[0] = 3;
    EXPECT_EQ(copy[0], 1);
    static_assert(toArray(Array<int, 0>{}).empty());
}

TEST(Kernel_Ops_ToArray, moving_mixed_rows_preserves_ownership) {
    struct Sample {
        std::unique_ptr<int> value;
    };
    Array<Sample[2], 1> xs{};
    xs[0][1].value = std::make_unique<int>(42);
    const auto* address = xs[0][1].value.get();
    const auto result = toArray(std::move(xs));
    EXPECT_EQ(xs[0][1].value, nullptr);
    EXPECT_EQ(result[0][1].value.get(), address);
}

TEST(Kernel_Ops_ToArray, character_rows_respect_their_bounds) {
    char rows[2][3] = {
      {'a', 'b',  'c'},
      {'d', '\0', 'e'}
    };
    const auto words = toArray(rows);
    rows[0][0] = 'x';
    EXPECT_EQ(words, (Array<String, 2>{"abc", "d"}));
    EXPECT_EQ(toArray(rows[1]), (Array<char, 3>{'d', '\0', 'e'}));
}

TEST(Kernel_Ops_ToVector, lists_become_owned_vectors) {
    EXPECT_TRUE(toVector(std::initializer_list<int>{}).empty());
    EXPECT_EQ(toVector({1, 2, 3}), (Vector<int>{1, 2, 3}));
    const auto words = toVector<const char*>({"one", nullptr});
    EXPECT_EQ(words, (Vector<String>{"one", ""}));
}

TEST(Kernel_Ops_ToVector, nested_lists_keep_empty_and_ragged_rows) {
    using Row = std::initializer_list<int>;
    const auto rows = toVector<Row>({
      {1, 2},
      {},
      {3}
    });
    ASSERT_EQ(rows.size(), 3u);
    EXPECT_EQ(rows[0], (Vector<int>{1, 2}));
    EXPECT_TRUE(rows[1].empty());
    EXPECT_EQ(rows[2], Vector<int>{3});
}

TEST(Kernel_Ops_Arrays, both_constructors_pack_tuple_fields) {
    char text[] = "one";
    Tuple<int, const char*> entries[] = {
      Tuple{1, text}
    };
    auto fixed = toArray(entries);
    auto dynamic = toVector({entries[0]});
    using Entry = Tuple<int, String>;
    static_assert(std::is_same_v<decltype(fixed), Array<Entry, 1>>);
    static_assert(std::is_same_v<decltype(dynamic), Vector<Entry>>);

    text[0] = 'X';
    EXPECT_EQ(fixed[0], (Entry{1, "one"}));
    ASSERT_EQ(dynamic.size(), 1u);
    EXPECT_EQ(dynamic[0], fixed[0]);
}

TEST(Kernel_Ops_Arrays, only_the_list_dimension_is_dynamic) {
    using List = std::initializer_list<int>;
    using Row = Array<int, 2>;
    const Array<List, 1> lists{{{1, 2}}};
    const auto fixed = toArray(lists);
    const auto dynamic = toVector({
      Row{1, 2}
    });
    static_assert(std::is_same_v<decltype(fixed), const Array<Vector<int>, 1>>);
    static_assert(std::is_same_v<decltype(dynamic), const Vector<Row>>);
    EXPECT_EQ(fixed[0], (Vector<int>{1, 2}));
    EXPECT_EQ(dynamic[0], (Row{1, 2}));
}
