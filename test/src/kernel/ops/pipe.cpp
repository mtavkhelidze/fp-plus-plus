/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::laws;
using namespace fp::test;

TEST(Kernel_Ops_Pipe, forwards_the_input_and_intermediate_result) {
    auto first = [](int&& x) { return x + 1; };
    auto second = [](int&& x) { return x * 2; };
    auto program = pipe(first, second);
    static_assert(!std::is_invocable_v<decltype(program), int&>);
    EXPECT_EQ(dollar(program, 20), 42);
}

TEST(Kernel_Ops_Pipe, rejects_void_at_either_stage) {
    auto discard_result = [](int) {};
    static_assert(
      !std::is_invocable_v<decltype(pipe(discard_result, square)), int>
    );
    static_assert(
      !std::is_invocable_v<decltype(pipe(square, discard_result)), int>
    );
}

TEST(Kernel_Ops_Pipe, lifts_then_maps) {
    auto program = pipe(lift<Id>(square), fmap(triple));
    auto result = program(4);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 48);
}

RC_GTEST_PROP(Kernel_Ops_Pipe_Laws, left_identity, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(PipeLaws::left_identity(square, a));
}

RC_GTEST_PROP(Kernel_Ops_Pipe_Laws, right_identity, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(PipeLaws::right_identity(square, a));
}

RC_GTEST_PROP(Kernel_Ops_Pipe_Laws, associativity, ()) {
    auto i = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(PipeLaws::associativity(square, triple, halve, i));
}

RC_GTEST_PROP(Kernel_Ops_Pipe_Laws, variadic_consistency, ()) {
    auto i = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(PipeLaws::variadic(triple, halve, square, i));
}
