/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp;
using namespace fp::kernel::traits;

namespace {
template <typename A>
struct Reading
    : internal::storage::EnableStorage<Reading<A>>
    , kernel::mixins::WithMonad<Reading<A>> {};
}  // namespace

TEST(Kernel_Mixins_WithMonad, combines_map_ap_and_flat_map) {
    static_assert(has_map<Reading<Unit>>);
    static_assert(has_ap<Reading<Unit>>);
    static_assert(has_flat_map<Reading<Unit>>);
    static_assert(!has_extract<Reading<Unit>>);
}
