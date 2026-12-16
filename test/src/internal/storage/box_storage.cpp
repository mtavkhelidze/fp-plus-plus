/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <type_traits>

using namespace fp;
using namespace fp::internal::storage;

template <typename A>
struct TestStruct : StorageBox<TestStruct<A>> {
    using Base = StorageBox<TestStruct<A>>;
    using Base::Base;

    static auto store(auto&& x) -> auto {
        return Base::put(std::forward<decltype(x)>(x));
    }

    [[nodiscard]] auto value() const -> auto& { return this->get(); }
};

TEST(Internal_Storage_BoxStorage, copy_assignment_is_shallow) {
    auto a = TestStruct<String>::store(String("foo"));
    // Get the address of the string data in 'a'
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdangling-gsl"
    auto a_ptr = (uintptr_t)(a.value().c_str());
#pragma clang diagnostic pop
    TestStruct<String> b = TestStruct<String>::store(String("bar"));

    b = a;  // copy assignment

    EXPECT_EQ(b.value(), a.value());  // Content is equal ("foo")
    EXPECT_EQ((uintptr_t)(b.value().c_str()), a_ptr);
}

TEST(Internal_Storage_BoxStorage, copy_constructor_preserves_value) {
    auto a = TestStruct<String>::store("abc");
    const auto b = a;
    EXPECT_EQ(b.value(), "abc");
}

TEST(Internal_Storage_BoxStorage, const_accessors) {
    auto box = TestStruct<String>::store(String("const test"));
    const auto& const_box = box;
    EXPECT_EQ(const_box.value(), "const test");
}

TEST(Internal_Storage_BoxStorage, doesnt_allow_move) {
    static_assert(
      !std::is_move_constructible_v<StorageBox<TestStruct<String>>>,
      "StorageBox should not be move constructible"
    );
    static_assert(
      !std::is_move_assignable_v<StorageBox<TestStruct<String>>>,
      "StorageBox should not be move assignable"
    );
}

TEST(
  Internal_Storage_BoxStorage, multiple_copies_share_data
) {  // Renamed for clarity
    auto a = TestStruct<String>::store(String("copytest"));
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdangling-gsl"
    auto a_ptr = (uintptr_t)(a.value().c_str());
#pragma clang diagnostic pop

    const auto b = a;
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdangling-gsl"
    auto b_ptr = (uintptr_t)(b.value().c_str());  // Should be same as a_ptr
#pragma clang diagnostic pop

    const auto c = b;
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdangling-gsl"
    auto c_ptr = (uintptr_t)(c.value().c_str());  // Should be same as a_ptr
#pragma clang diagnostic pop

    EXPECT_EQ(a.value(), b.value());
    EXPECT_EQ(b.value(), c.value());

    EXPECT_EQ(a_ptr, b_ptr);
    EXPECT_EQ(b_ptr, c_ptr);
    EXPECT_EQ(a_ptr, c_ptr);
}

TEST(Internal_Storage_BoxStorage, put_and_get_complex_type) {
    auto box = TestStruct<String>::store(String("hello"));
    EXPECT_EQ(box.value(), "hello");
}

TEST(Internal_Storage_BoxStorage, self_copy_assignment_is_safe) {
    auto a = TestStruct<String>::store(String("safe"));
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wself-assign-overloaded"
    a = a;
#pragma clang diagnostic pop
    EXPECT_EQ(a.value(), "safe");
}

TEST(Internal_Storage_BoxStorage, requires_an_initial_value) {
    static_assert(!std::is_default_constructible_v<TestStruct<String>>);
    const Box<String> input("hello");
    const auto stored = TestStruct<String>::store(input);
    EXPECT_EQ(&stored.value(), &input.get());
}

TEST(Internal_Storage_BoxStorage, stores_null_smart_pointers) {
    using Shared = std::shared_ptr<String>;
    using Unique = std::unique_ptr<String>;
    const auto shared = TestStruct<Shared>::store(Shared{});
    const auto unique = TestStruct<Unique>::store(Unique{});
    EXPECT_EQ(shared.value(), nullptr);
    EXPECT_EQ(unique.value(), nullptr);
}

TEST(Internal_Storage_BoxStorage, stores_null_c_string_as_empty_string) {
    const char* missing = nullptr;
    EXPECT_EQ(TestStruct<String>::store(missing).value(), "");
}

TEST(Internal_Storage_BoxStorage, stores_unit) {
    EXPECT_EQ(TestStruct<Unit>::store(unit()).value(), unit());
}

TEST(Internal_Storage_BoxStorage, works_with_custom_struct) {
    struct MyStruct {
        int x;
        String y;
        auto operator==(const MyStruct&) const -> bool = default;
    };

    MyStruct input{.x = 42, .y = "hello"};
    auto box = TestStruct<MyStruct>::store(input);
    EXPECT_EQ(box.value(), input);
}
