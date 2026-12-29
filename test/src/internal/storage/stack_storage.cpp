/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>
#include <utility>

using fp::internal::storage::StorageStack;

TEST(Internal_Storage_StorageStack, requires_an_initial_value) {
    static_assert(!std::is_default_constructible_v<StorageStack<int>>);
    constexpr auto value = StorageStack<int>::put(42);
    static_assert(std::is_same_v<decltype(value.get()), const int&>);
    static_assert(value.get() == 42);
}

TEST(Internal_Storage_StorageStack, copy_assignment_copies_value) {
    auto original = StorageStack<int>::put(123);
    auto copy = StorageStack<int>::put(0);
    copy = original;
    EXPECT_EQ(copy.get(), 123);
    EXPECT_EQ(original.get(), 123);
}

TEST(Internal_Storage_StorageStack, copy_constructor_copies_value) {
    auto original = StorageStack<int>::put(99);
    const auto copy = original;
    EXPECT_EQ(copy.get(), 99);
    EXPECT_EQ(original.get(), 99);
}

TEST(Internal_Storage_StorageStack, self_assignment_does_nothing) {
    auto stored = StorageStack<int>::put(123);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wself-assign-overloaded"
    stored = stored;
#pragma clang diagnostic pop

    EXPECT_EQ(stored.get(), 123);
}

TEST(Internal_Storage_StorageStack, move_assignment_uses_copy) {
    auto original = StorageStack<int>::put(99);
    auto moved = StorageStack<int>::put(0);
    moved = std::move(original);  // NOLINT
    EXPECT_EQ(moved.get(), 99);
    EXPECT_EQ(original.get(), 99);
}

TEST(Internal_Storage_StorageStack, stores_double) {
    auto stored = StorageStack<double>::put(3.14);
    EXPECT_DOUBLE_EQ(stored.get(), 3.14);
}
