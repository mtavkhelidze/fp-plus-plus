/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Kernel_Mixins_WithMonad, combines_map_ap_and_flat_map) {
    static_assert(is_monad<StructMonad>);
    static_assert(has_map<StructMonad<Unit>>);
    static_assert(has_ap<StructMonad<Unit>>);
    static_assert(has_flat_map<StructMonad<Unit>>);
    static_assert(!has_flat_map<StructApplicative<Unit>>);
}
