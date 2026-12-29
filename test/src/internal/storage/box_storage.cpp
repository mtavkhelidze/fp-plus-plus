/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>
#include <utility>

using namespace fp;
using fp::internal::storage::StorageBox;

TEST(Internal_Storage_BoxStorage, requires_an_initial_value) {
    static_assert(!std::is_default_constructible_v<StorageBox<String>>);

    const auto empty = StorageBox<String>::put(String{});
    static_assert(std::is_same_v<decltype(empty.get()), const String&>);
    EXPECT_TRUE(empty.get().empty());
    EXPECT_EQ(StorageBox<Unit>::put(unit()).get(), unit());
}

TEST(Internal_Storage_BoxStorage, copies_share_the_stored_object) {
    auto original = StorageBox<String>::put(String("north"));
    auto copy = original;
    auto assigned = StorageBox<String>::put(String("south"));
    assigned = copy;

    EXPECT_EQ(&original.get(), &copy.get());
    EXPECT_EQ(&original.get(), &assigned.get());
    EXPECT_EQ(assigned.get(), "north");
}

TEST(Internal_Storage_BoxStorage, rvalues_keep_the_source_populated) {
    auto original = StorageBox<String>::put(String("north"));
    auto copy = std::move(original);
    EXPECT_EQ(&original.get(), &copy.get());
    EXPECT_EQ(original.get(), "north");

    auto assigned = StorageBox<String>::put(String("south"));
    assigned = std::move(original);
    EXPECT_EQ(&original.get(), &assigned.get());
    EXPECT_EQ(original.get(), "north");
}

TEST(Internal_Storage_BoxStorage, self_copy_assignment_is_safe) {
    auto a = StorageBox<String>::put(String("safe"));
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wself-assign-overloaded"
    a = a;
#pragma clang diagnostic pop
    EXPECT_EQ(a.get(), "safe");
}

TEST(Internal_Storage_BoxStorage, copies_an_lvalue_and_moves_an_rvalue) {
    Vector<int> input{1, 2};
    auto copy = StorageBox<Vector<int>>::put(input);
    input[0] = 42;
    EXPECT_EQ(copy.get()[0], 1);

    const auto* buffer = input.data();
    auto moved = StorageBox<Vector<int>>::put(std::move(input));
    EXPECT_EQ(moved.get().data(), buffer);
    EXPECT_EQ(moved.get()[0], 42);
}

TEST(Internal_Storage_BoxStorage, copies_can_outlive_the_original) {
    struct User {
        String name;
        Vector<String> roles;
    };

    const auto copy = [] {
        const auto original = StorageBox<User>::put(User{"Misha", {"author"}});
        auto copy = original;
        return copy;
    }();
    EXPECT_EQ(copy.get().name, "Misha");
    EXPECT_EQ(copy.get().roles, Vector<String>{"author"});
}
