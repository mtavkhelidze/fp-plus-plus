/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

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

static_assert(IsWithPure<StructWithPure>, "StructWithPure must have ::pure");
static_assert(
  HasPure<StructWithPure<Unit>>, "StructWithPure<int> must have ::pure"
);
static_assert(
  HasPure<StructWithPure<String>>, "StructWithPure<String> must have a ::pure"
);
static_assert(HasPure<PureOnly<int>>);
static_assert(!HasExtract<PureOnly<int>>);

TEST(Kernel_Mixins_WithPure, preserves_an_explicit_const_value_type) {
    using FA = StructWithPure<const int>;
    static_assert(HasPure<FA>);
    auto fa = FA::pure(42);
    static_assert(std::same_as<decltype(fa), FA>);
    ASSERT_EQ(extract(fa), 42);
}

TEST(Kernel_Mixins_WithPure, uses_stack_for_trivial_type_const_int) {
    const int x = 42;
    auto val = StructWithPure<int>::pure(x);
    ASSERT_EQ(extract(val), 42);
    ASSERT_TRUE(val.is_stack());
}

TEST(Kernel_Mixins_WithPure, uses_box_for_non_trivial_type_const_string) {
    const auto str = String("string");
    auto val = StructWithPure<String>::pure(str);
    ASSERT_EQ(extract(val), "string");
    ASSERT_TRUE(val.is_box());
}

TEST(Kernel_Mixins_WithPure, uses_stack_for_trivial_type_int_rvalue) {
    auto val = StructWithPure<int>::pure(42);
    ASSERT_EQ(extract(val), 42);
    ASSERT_TRUE(val.is_stack());
}

TEST(Kernel_Mixins_WithPure, uses_stack_for_trivial_type_double) {
    auto val = StructWithPure<double>::pure(3.14);
    ASSERT_DOUBLE_EQ(extract(val), 3.14);
    ASSERT_TRUE(val.is_stack());
}

TEST(Kernel_Mixins_WithPure, strips_const_ref_to_fundamental) {
    const int& x = 42;
    auto val = StructWithPure<int>::pure(x);
    ASSERT_EQ(extract(val), 42);
    ASSERT_TRUE(val.is_stack());
}

TEST(Kernel_Mixins_WithPure, uses_box_for_string_literal) {
    auto val = StructWithPure<String>::pure("hello");
    ASSERT_EQ(extract(val), "hello");
    ASSERT_TRUE(val.is_box());
}

TEST(Kernel_Mixins_WithPure, uses_box_for_vector) {
    Vector<int> v = {1, 2, 3};
    auto val = StructWithPure<Vector<int>>::pure(v);
    ASSERT_EQ(extract(val), v);
    ASSERT_TRUE(val.is_box());
}

TEST(Kernel_Mixins_WithPure, copy_shares_data) {
    auto a = StructWithPure<String>::pure(String("shared"));
    auto b = a;
    ASSERT_EQ(extract(a), extract(b));
    ASSERT_EQ(&extract(a), &extract(b));  // same underlying data
}

TEST(Kernel_Mixins_WithPure, unit_value_uses_box) {
    auto val = StructWithPure<fp::Unit>::pure(fp::unit());
    ASSERT_TRUE(val.is_box());
}
