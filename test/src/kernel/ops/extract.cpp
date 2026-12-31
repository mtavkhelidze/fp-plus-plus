/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string_view>
#include <type_traits>

using namespace fp;
using namespace fp::test;

namespace {
template <typename A>
constexpr bool accepts = requires(const StructPointed<A>& fa) { extract(fa); };
}  // namespace

TEST(Kernel_Ops_Extract, reads_the_stored_value_by_const_reference) {
    constexpr auto fa = pure<StructPointed>(42);
    static_assert(std::is_same_v<decltype(extract(fa)), const int&>);
    static_assert(extract(fa) == 42);
}

TEST(Kernel_Ops_Extract, requires_a_guaranteed_value) {
    static_assert(!kernel::traits::is_copointed<Either>);
    static_assert(!std::is_invocable_v<decltype(extract), Either<String, int>>);
}

TEST(Kernel_Ops_Extract, rejects_invalid_value_types) {
    static_assert(!accepts<const int>);
    static_assert(!accepts<int&>);
    static_assert(!accepts<void>);
    static_assert(!accepts<int*>);
    static_assert(!accepts<const char*>);
    static_assert(!accepts<std::string_view>);
    static_assert(!accepts<Vector<std::string_view>>);
}
