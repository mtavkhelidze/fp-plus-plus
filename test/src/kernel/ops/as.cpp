/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::test;

// as returns a reusable arrow over any F<A>
TEST(Kernel_Ops_As, returns_arrow_over_functor) {
    auto asMisha = as(String("misha"));
    auto fa = pure<StructWithPure>(42);
    auto fb = pure<StructWithPure>(String("hello"));
    static_assert(
      std::is_same_v<decltype(asMisha(fa)), StructWithPure<String>>
    );
    static_assert(
      std::is_same_v<decltype(asMisha(fb)), StructWithPure<String>>
    );
    ASSERT_EQ(extract(asMisha(fa)), "misha");
    ASSERT_EQ(extract(asMisha(fb)), "misha");
}

// cast normalisation
TEST(Kernel_Ops_As, cstring_normalised_to_string) {
    auto asMisha = as("misha");
    auto fa = pure<StructWithPure>(42);
    static_assert(
      std::is_same_v<decltype(asMisha(fa)), StructWithPure<String>>
    );
    ASSERT_EQ(extract(asMisha(fa)), String("misha"));
}
