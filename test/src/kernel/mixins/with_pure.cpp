/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <string_view>
#include <type_traits>
#include <utility>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

namespace {
template <typename A>
struct PureOnly {
    A payload;

    // @sig: pure :: A -> PureOnly<A>
    static auto pure(A value) -> PureOnly { return {std::move(value)}; }
};
}  // namespace

TEST(Kernel_Mixins_WithPure, construction_and_extraction_are_independent) {
    static_assert(is_with_pure<StructWithPure>);
    static_assert(has_pure<StructWithPure<Unit>>);
    static_assert(has_pure<StructWithPure<String>>);
    static_assert(has_pure<PureOnly<int>>);
    static_assert(!has_extract<PureOnly<int>>);
}

TEST(Kernel_Mixins_WithPure, invalid_payloads_fail_the_capability_check) {
    static_assert(!has_pure<StructWithPure<int&>, int&>);
    static_assert(!has_extract<StructWithPure<int&>>);
    static_assert(!has_pure<StructWithPure<void>, int>);
    static_assert(!has_pure<StructWithPure<int*>, int*>);
    static_assert(!has_pure<StructWithPure<const char*>>);
    static_assert(!has_pure<StructWithPure<std::string_view>, const char*>);
    static_assert(!has_extract<StructWithPure<Vector<std::string_view>>>);
}

TEST(Kernel_Mixins_WithPure, preserves_an_explicit_const_value_type) {
    using FA = StructWithPure<const int>;
    static_assert(has_pure<FA>);
    auto fa = FA::pure(42);
    static_assert(std::is_same_v<decltype(fa), FA>);
    ASSERT_EQ(extract(fa), 42);
}

TEST(Kernel_Mixins_WithPure, accepts_only_implicit_conversions) {
    static_assert(has_pure<StructWithPure<int>, short>);
    static_assert(!has_pure<StructWithPure<Vector<int>>, int>);

    auto fa = StructWithPure<double>::pure(42);
    static_assert(std::is_same_v<decltype(fa), StructWithPure<double>>);
    EXPECT_EQ(extract(fa), 42.0);
}

TEST(Kernel_Mixins_WithPure, lifting_uses_the_requested_payload) {
    using Entry = Pair<int, String>;
    using Reading = StructWithPure<Entry>;
    static_assert(!has_pure<Reading, Pair<int, std::nullptr_t>>);
    Pair<short, const char*> input{42, nullptr};
    auto fa = Reading::pure(input);
    static_assert(std::is_same_v<decltype(fa), Reading>);
    static_assert(std::is_same_v<decltype(extract(fa)), const Entry&>);
    EXPECT_EQ(extract(fa), (Entry{42, ""}));
}

TEST(Kernel_Mixins_WithPure, copying_follows_the_selected_backend) {
    auto count = StructWithPure<int>::pure(42);
    auto other = count;
    EXPECT_EQ(extract(other), extract(count));
    EXPECT_NE(&extract(other), &extract(count));

    auto text = StructWithPure<String>::pure("shared");
    auto copy = text;
    EXPECT_EQ(&extract(copy), &extract(text));
}
