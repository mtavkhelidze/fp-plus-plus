/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;

namespace {
template <typename A>
struct Reading
    : internal::storage::EnableStorage<Reading<A>>
    , kernel::mixins::WithCopointed<Reading<A>> {};

template <typename A>
struct ByValue {
    auto extract() const -> A;
};
}  // namespace

TEST(Kernel_Mixins_WithCopointed, method_and_free_call_read_the_same_value) {
    static_assert(has_extract<Reading<String>>);
    const auto fa = pure<Reading>("north");
    static_assert(std::is_same_v<decltype(fa.extract()), const String&>);
    EXPECT_EQ(&fa.extract(), &extract(fa));
}

TEST(Kernel_Mixins_WithCopointed, method_must_return_a_const_reference) {
    static_assert(!has_extract<ByValue<Unit>>);
}
