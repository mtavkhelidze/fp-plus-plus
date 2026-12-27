/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <initializer_list>
#include <memory>
#include <type_traits>
#include <utility>

using fp::internal::storage::Box;

TEST(Internal_Storage_Box, accepts_implicit_conversions_to_the_payload) {
    const short value = 42;
    const Box<int> box(value);
    EXPECT_EQ(box.get(), 42);

    static_assert(!std::constructible_from<Box<fp::Vector<int>>, int>);
}

TEST(Internal_Storage_Box, raw_pointers_cannot_transfer_ownership) {
    using fp::Unit;
    static_assert(!std::constructible_from<Box<fp::Unique<Unit>>, Unit*>);
    static_assert(!std::constructible_from<Box<fp::Shared<Unit>>, Unit*>);
}

TEST(Internal_Storage_Box, raw_pointers_keep_the_address_and_prevent_writes) {
    int value = 1;
    auto box = Box(&value);
    static_assert(std::same_as<decltype(box), Box<fp::Ptr<int>>>);
    static_assert(std::same_as<decltype(box.get()), const int* const&>);
    static_assert(!std::is_assignable_v<decltype(*box.get()), int>);
    EXPECT_EQ(box.get(), &value);
    value = 2;
    EXPECT_EQ(*box.get(), 2);
}

TEST(Internal_Storage_Box, explicit_boxes_keep_the_declared_pointer_type) {
    int value = 1;
    Box<int*> box(&value);
    static_assert(std::same_as<decltype(box)::kind, int*>);
    static_assert(std::same_as<decltype(box.get()), int* const&>);
    EXPECT_EQ(box.get(), &value);

    int xs[] = {1, 2};
    const Box<int*> from_array(xs);
    EXPECT_EQ(from_array.get(), &xs[0]);
}

TEST(Internal_Storage_Box, get_protects_the_pointer_and_its_immediate_pointee) {
    int value = 1;
    int* p = &value;
    auto box = Box(&p);
    static_assert(
      !std::is_assignable_v<decltype(box.get()), decltype(nullptr)>
    );
    static_assert(
      !std::is_assignable_v<decltype(*box.get()), decltype(nullptr)>
    );
    **box.get() = 42;
    EXPECT_EQ(value, 42);
}

TEST(Internal_Storage_Box, nested_pointers_preserve_an_existing_const_pointee) {
    const int value = 1;
    const int* p = &value;
    auto box = Box(&p);
    static_assert(!std::is_assignable_v<decltype(**box.get()), int>);
    EXPECT_EQ(**box.get(), value);
}

TEST(Internal_Storage_Box, a_typed_null_pointer_is_a_stored_value) {
    int* p = nullptr;
    const auto box = Box(p);
    ASSERT_FALSE(box.empty());
    EXPECT_EQ(box.get(), nullptr);
}

TEST(Internal_Storage_Box, fixed_arrays_own_their_elements) {
    int input[] = {1, 2, 3};
    const auto box = Box(input);
    input[0] = 9;
    EXPECT_EQ(box.get(), (fp::Array<int, 3>{1, 2, 3}));
}

TEST(Internal_Storage_Box, unchanged_arrays_go_directly_into_storage) {
    struct Item {
        int copies = 0;
        int moves = 0;

        Item() = default;
        Item(const Item& x) : copies(x.copies + 1), moves(x.moves) {}
        Item(Item&& x) noexcept : copies(x.copies), moves(x.moves + 1) {}
    };

    fp::Array<Item, 1> xs{};
    const auto copied = Box(xs);
    const auto moved = Box(std::move(xs));
    EXPECT_EQ(copied.get()[0].copies, 1);
    EXPECT_EQ(copied.get()[0].moves, 0);
    EXPECT_EQ(moved.get()[0].copies, 0);
    EXPECT_EQ(moved.get()[0].moves, 1);
}

TEST(Internal_Storage_Box, pointer_arrays_copy_addresses_and_preserve_nulls) {
    int value = 1;
    int* input[] = {&value, nullptr};
    const auto box = Box(input);
    input[0] = nullptr;
    value = 2;
    ASSERT_EQ(box.get()[0], &value);
    EXPECT_EQ(*box.get()[0], 2);
    EXPECT_EQ(box.get()[1], nullptr);
}

TEST(Internal_Storage_Box, a_matrix_preserves_row_order_and_owns_its_rows) {
    int input[2][3] = {
      {1, 2, 3},
      {4, 5, 6},
    };
    const auto box = Box(input);
    input[1][2] = 0;
    const fp::Matrix<int, 2, 3> expected{
      {{1, 2, 3}, {4, 5, 6}},
    };
    EXPECT_EQ(box.get(), expected);
    EXPECT_EQ(box.get()[1][2], 6);
}

TEST(Internal_Storage_Box, zero_length_arrays_are_present_values) {
    const auto box = Box(fp::Array<int, 0>{});
    ASSERT_FALSE(box.empty());
    EXPECT_TRUE(box.get().empty());
}

TEST(Internal_Storage_Box, moving_mixed_arrays_transfers_each_element) {
    fp::Array<std::unique_ptr<int>[2], 1> input{};
    input[0][1] = std::make_unique<int>(42);
    const auto box = Box(std::move(input));
    EXPECT_EQ(input[0][1], nullptr);
    ASSERT_NE(box.get()[0][1], nullptr);
    EXPECT_EQ(*box.get()[0][1], 42);
}

TEST(Internal_Storage_Box, fixed_character_rows_stop_at_their_own_bounds) {
    char text[2][3] = {
      {'a', 'b',  'c'},
      {'d', '\0', 'e'},
    };
    const auto rows = Box(text);
    text[0][0] = 'x';
    EXPECT_EQ(rows.get(), (fp::Array<fp::String, 2>{"abc", "d"}));

    const auto letters = Box(fp::Array<char, 3>{'d', '\0', 'e'});
    EXPECT_EQ(letters.get()[2], 'e');
}

TEST(Internal_Storage_Box, fixed_arrays_copy_c_strings_and_handle_null) {
    char text[] = "abc";
    const char* words[] = {text, nullptr};
    const auto box = Box(words);
    text[0] = 'x';
    EXPECT_EQ(box.get(), (fp::Array<fp::String, 2>{"abc", ""}));
}

TEST(Internal_Storage_Box, empty_initializer_lists_store_empty_vectors) {
    const auto box = Box(std::initializer_list<int>{});
    ASSERT_FALSE(box.empty());
    EXPECT_TRUE(box.get().empty());
}

TEST(Internal_Storage_Box, vector_elements_outlive_the_initializer_list) {
    const auto box = [] {
        const std::initializer_list<fp::String> words{"one", "two"};
        return Box(words);
    }();
    EXPECT_EQ(box.get(), (fp::Vector<fp::String>{"one", "two"}));
}

TEST(Internal_Storage_Box, initializer_lists_copy_text_and_handle_nulls) {
    char text[] = "one";
    const auto box = Box(std::initializer_list<const char*>{text, nullptr});
    text[0] = 'x';
    EXPECT_EQ(box.get(), (fp::Vector<fp::String>{"one", ""}));
}

TEST(Internal_Storage_Box, initializer_lists_keep_fixed_rows_in_order) {
    using Row = fp::Array<int, 3>;
    const auto box = Box(
      std::initializer_list{
        Row{1, 2, 3},
        Row{4, 5, 6},
    }
    );
    ASSERT_EQ(box.get().size(), 2U);
    EXPECT_EQ(box.get()[0], (Row{1, 2, 3}));
    EXPECT_EQ(box.get()[1], (Row{4, 5, 6}));
}

TEST(Internal_Storage_Box, ragged_rows_outlive_their_initializer_lists) {
    using Row = std::initializer_list<int>;
    const auto box = Box(
      std::initializer_list{
        Row{1, 2},
        Row{},
        Row{3},
    }
    );
    ASSERT_EQ(box.get().size(), 3U);
    EXPECT_EQ(box.get()[0], (fp::Vector{1, 2}));
    EXPECT_TRUE(box.get()[1].empty());
    EXPECT_EQ(box.get()[2], fp::Vector{3});
}

TEST(Internal_Storage_Box, character_arrays_and_pointers_copy_text_until_null) {
    char text[] = "abc\0xyz";
    char* p = text;
    const char* cp = text;

    const auto from_array = Box(text);
    const auto from_pointer = Box(p);
    const auto from_const_pointer = Box(cp);
    text[0] = 'x';

    EXPECT_EQ(from_array.get(), "abc");
    EXPECT_EQ(from_pointer.get(), "abc");
    EXPECT_EQ(from_const_pointer.get(), "abc");
}

TEST(Internal_Storage_Box, character_arrays_end_at_the_first_null_or_bound) {
    char full[3] = {'a', 'b', 'c'};
    const char fixed[3] = {'x', 'y', 'z'};
    const char partial[3] = {'a', '\0', 'c'};
    EXPECT_EQ(Box(full).get(), "abc");
    EXPECT_EQ(Box(fixed).get(), "xyz");
    EXPECT_EQ(Box(partial).get(), "a");
    EXPECT_EQ(Box<fp::String>({'a', '\0', 'c'}).get(), "a");
}

TEST(Internal_Storage_Box, character_arrays_of_unknown_bound_end_at_null) {
    const char (&text)[] = "abc\0xyz";
    EXPECT_EQ(Box(text).get(), "abc");
}

TEST(Internal_Storage_Box, null_character_pointers_store_empty_strings) {
    char* p = nullptr;
    const char* cp = nullptr;
    const auto from_pointer = Box(p);
    const auto from_const_pointer = Box(cp);

    ASSERT_FALSE(from_pointer.empty());
    EXPECT_TRUE(from_pointer.get().empty());
    ASSERT_FALSE(from_const_pointer.empty());
    EXPECT_TRUE(from_const_pointer.get().empty());
}

TEST(Internal_Storage_Box, reboxing_preserves_the_type_and_shares_storage) {
    using B = Box<int>;
    static_assert(std::same_as<fp::cast<B&>, int>);
    static_assert(std::same_as<fp::cast<const B&>, int>);
    static_assert(std::same_as<fp::cast<B&&>, int>);

    auto original = Box(42);
    auto copy = Box(Box(original));
    static_assert(std::same_as<decltype(copy), B>);
    EXPECT_EQ(&copy.get(), &original.get());
}

TEST(Internal_Storage_Box, moving_a_box_leaves_the_source_intact) {
    auto source = Box(42);
    auto constructed = Box(std::move(source));  // NOLINT
    ASSERT_FALSE(source.empty());
    EXPECT_EQ(&constructed.get(), &source.get());

    Box<int> assigned;
    assigned = std::move(source);  // NOLINT
    ASSERT_FALSE(source.empty());
    EXPECT_EQ(&assigned.get(), &source.get());
}

TEST(Internal_Storage_Box, reboxing_an_empty_box_preserves_its_type) {
    const Box<int> empty;
    auto copy = Box(Box(empty));
    static_assert(std::same_as<decltype(copy), Box<int>>);
    EXPECT_TRUE(copy.empty());
}

static auto increment(int x) noexcept -> int { return x + 1; }

TEST(Internal_Storage_Box, stores_a_function_by_address) {
    const auto box = Box(increment);
    EXPECT_EQ(box.get(), &increment);
    EXPECT_EQ(box.get()(41), 42);
}

TEST(Internal_Storage_Box, preserves_captures_and_generic_calls) {
    auto add = [offset = 2](auto x) { return x + offset; };
    const auto box = Box(add);
    static_assert(std::same_as<decltype(box)::kind, decltype(add)>);
    EXPECT_EQ(box.get()(40), 42);
    EXPECT_EQ(box.get()(0.5), 2.5);
}

TEST(Internal_Storage_Box, copies_of_a_box_share_a_move_only_callable) {
    auto above = [limit = std::make_unique<const int>(10)](int x) {
        return x > *limit;
    };
    const auto box = Box(std::move(above));
    static_assert(std::same_as<decltype(box)::kind, decltype(above)>);
    const auto copy = box;
    EXPECT_EQ(&copy.get(), &box.get());
    EXPECT_TRUE(copy.get()(11));
}

TEST(Internal_Storage_Box, shared_pointers_retain_shared_ownership) {
    auto p = std::make_shared<int>(42);
    const auto box = Box(p);

    EXPECT_EQ(p.use_count(), 2);
    EXPECT_EQ(box.get().get(), p.get());

    p.reset();
    ASSERT_NE(box.get(), nullptr);
    EXPECT_EQ(*box.get(), 42);
}

TEST(Internal_Storage_Box, moving_a_shared_pointer_transfers_its_share) {
    auto p = std::make_shared<int>(42);
    const auto box = Box(std::move(p));

    EXPECT_EQ(p, nullptr);
    EXPECT_EQ(box.get().use_count(), 1);
}

TEST(Internal_Storage_Box, takes_ownership_of_a_unique_pointer) {
    auto p = std::make_unique<int>(42);
    const auto* address = p.get();
    const auto box = Box(std::move(p));
    static_assert(std::same_as<decltype(box)::kind, fp::Unique<int>>);

    EXPECT_EQ(p, nullptr);
    ASSERT_EQ(box.get().get(), address);
    EXPECT_EQ(*box.get(), 42);

    const auto copy = box;
    EXPECT_EQ(&copy.get(), &box.get());
}

TEST(Internal_Storage_Box, converts_unique_pointers_without_copying) {
    auto p = std::make_unique<int>(42);
    const auto* address = p.get();
    const Box<fp::Unique<const int>> box(std::move(p));
    EXPECT_EQ(p, nullptr);
    EXPECT_EQ(box.get().get(), address);
}
