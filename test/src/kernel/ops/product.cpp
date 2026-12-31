/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>

using namespace fp;
using namespace fp::test;

// same type
TEST(Kernel_Ops_Product, same_primitive_type) {
    auto fa = pure<StructPointed>(9);
    auto fb = pure<StructPointed>(5);
    auto pfa = product(fa);

    auto actual = extract(pfa(fb));
    auto expected = extract(pure<StructPointed>(Tuple{9, 5}));
    ASSERT_EQ(actual, expected);
}

// different types
// zip is an alias
TEST(Kernel_Ops_Product, mixed_primitive_and_complex_types) {
    auto fa = pure<StructPointed>("nine");
    auto fb = pure<StructPointed>(5);
    auto pfa = zip(fa);

    const Tuple<String, int> actual = extract(pfa(fb));
    auto expected = extract(pure<StructPointed>(Tuple{"nine", 5}));
    ASSERT_EQ(actual, expected);
}

TEST(Kernel_Ops_Product, is_reusable) {
    auto fa = pure<StructPointed>(9);
    auto fb = pure<StructPointed>(5);
    auto pfa = product(fa);
    ASSERT_EQ(extract(pfa(fa)), extract(pure<StructPointed>(Tuple{9, 9})));
    ASSERT_EQ(extract(pfa(fb)), extract(pure<StructPointed>(Tuple{9, 5})));
}
