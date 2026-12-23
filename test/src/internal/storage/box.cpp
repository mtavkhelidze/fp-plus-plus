/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <type_traits>

using fp::internal::storage::Box;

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
