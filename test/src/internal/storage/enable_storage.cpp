/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <span>
#include <type_traits>
#include <utility>

using fp::String;
using fp::internal::storage::EnableStorage;

namespace {
template <typename A>
struct Reading : EnableStorage<Reading<A>> {
    // @sig: Reading :: A -> Reading<A>
    explicit constexpr Reading(A a)
        : EnableStorage<Reading<A>>(std::in_place, std::move(a)) {}

    // @sig: value :: Reading<A> -> A
    [[nodiscard]] constexpr auto value() const noexcept -> const A& {
        return this->get();
    }

    // @sig: stores_inline :: Reading<A> -> Bool
    [[nodiscard]] auto stores_inline() const -> bool {
        const void* addr = &value();
        const auto bytes = std::as_bytes(std::span{this, 1});
        return std::ranges::any_of(bytes, [addr](const auto& byte) {
            return &byte == addr;
        });
    }
};
}  // namespace

TEST(Internal_Storage_EnableStorage, provides_neither_pure_nor_extract) {
    static_assert(!fp::kernel::traits::has_pure<Reading<int>>);
    static_assert(!fp::kernel::traits::has_extract<Reading<int>>);
}

TEST(Internal_Storage_EnableStorage, copies_an_inline_value) {
    constexpr Reading count{42};
    constexpr auto copy = count;
    static_assert(std::is_same_v<decltype(copy.value()), const int&>);
    static_assert(copy.value() == 42);
    EXPECT_TRUE(copy.stores_inline());
    EXPECT_NE(&copy.value(), &count.value());
}

TEST(Internal_Storage_EnableStorage, shares_a_boxed_value) {
    Reading text{String{"north"}};
    auto copy = text;
    static_assert(std::is_same_v<decltype(copy.value()), const String&>);
    EXPECT_EQ(copy.value(), "north");
    EXPECT_FALSE(copy.stores_inline());
    EXPECT_EQ(&copy.value(), &text.value());
}
