/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

namespace {
template <typename A>
struct ByValue {
    auto extract() const -> A;
};
}  // namespace

TEST(Kernel_Mixins_WithCopointed, method_and_free_call_read_the_same_value) {
    static_assert(has_extract<Id<String>>);
    const auto fa = pure<Id>("north");
    static_assert(std::is_same_v<decltype(fa.extract()), const String&>);
    EXPECT_EQ(&fa.extract(), &extract(fa));
}

TEST(Kernel_Mixins_WithCopointed, method_must_return_a_const_reference) {
    static_assert(!has_extract<ByValue<Unit>>);
}

TEST(Kernel_Mixins_WithCopointed, method_syntax_is_optional) {
    static_assert(is_copointed<NoMethods>);
    static_assert(!has_extract<NoMethods<Unit>>);
}
