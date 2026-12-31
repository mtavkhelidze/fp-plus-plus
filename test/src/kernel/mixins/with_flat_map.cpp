/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

namespace {
template <typename A>
struct Reading
    : internal::storage::EnableStorage<Reading<A>>
    , kernel::mixins::WithFlatMap<Reading<A>> {};
}  // namespace

TEST(Kernel_Mixins_WithFlatMap, adds_flat_map_independently) {
    static_assert(is_monad<NoMethods>);
    static_assert(!has_flat_map<NoMethods<Unit>>);
    static_assert(has_flat_map<Reading<Unit>>);
    static_assert(!has_map<Reading<Unit>>);
    static_assert(!has_ap<Reading<Unit>>);

    const auto fa = pure<Reading>(41);
    auto show = [](int x) { return pure<Reading>(std::to_string(x)); };

    auto result = fa.flatMap(show);
    static_assert(std::is_same_v<decltype(result), Reading<String>>);
    EXPECT_EQ(extract(result), extract(flatMap(show)(fa)));
}
