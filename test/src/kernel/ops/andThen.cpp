/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_AndThen, returns_chooses_second) {
    auto fa = pure<StructWithPure>(12);
    auto fb = pure<StructWithPure>(String("hello"));
    auto then = andThen(fa);
    auto result = then(fb);
    EXPECT_EQ(extract(result), "hello");
}

// reusability — same `then`, different fb
TEST(Kernel_Ops_AndThen, is_reusable) {
    auto fa = pure<StructWithPure>(12);
    auto then = andThen(fa);
    EXPECT_EQ(extract(then(pure<StructWithPure>(1))), 1);
    EXPECT_EQ(extract(then(pure<StructWithPure>(2))), 2);
}

TEST(Kernel_Ops_Before, returns_first) {
    auto fa = pure<StructWithPure>(12);
    auto fb = pure<StructWithPure>(String("hello"));
    auto result = before(fa)(fb);
    EXPECT_EQ(extract(result), 12);
}

TEST(Kernel_Ops_Before, is_reusable) {
    auto fa = pure<StructWithPure>(12);
    auto bef = before(fa);
    EXPECT_EQ(extract(bef(pure<StructWithPure>(1))), 12);
    EXPECT_EQ(extract(bef(pure<StructWithPure>(2))), 12);
}
