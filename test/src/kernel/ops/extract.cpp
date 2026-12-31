/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string_view>
#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Kernel_Ops_Extract, reads_the_stored_value_by_const_reference) {
    const auto fa = pure<StructPointed>(42);
    static_assert(has_extract<StructPointed<int>>);
    static_assert(std::is_same_v<decltype(extract(fa)), const int&>);
    EXPECT_EQ(extract(fa), 42);
}

TEST(Kernel_Ops_Extract, rejects_invalid_value_types) {
    static_assert(!has_extract<StructPointed<const int>>);
    static_assert(!has_extract<StructPointed<int&>>);
    static_assert(!has_extract<StructPointed<void>>);
    static_assert(!has_extract<StructPointed<int*>>);
    static_assert(!has_extract<StructPointed<const char*>>);
    static_assert(!has_extract<StructPointed<std::string_view>>);
    static_assert(!has_extract<StructPointed<Vector<std::string_view>>>);
}
