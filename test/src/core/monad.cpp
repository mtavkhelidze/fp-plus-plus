/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <string>

using namespace fp;
using namespace fp::laws;
using namespace fp::test;

RC_GTEST_PROP(Core_Monad_Laws, left_identity, ()) {
    const auto a = *rc::gen::arbitrary<int>();
    auto f = [](int x) -> StructMonad<String> {
        return pure<StructMonad>(std::to_string(x));
    };
    RC_ASSERT(MonadLaws<StructMonad>::left_identity(f, a));
}

RC_GTEST_PROP(Core_Monad_Laws, right_identity, ()) {
    auto fa = pure<StructMonad>(*rc::gen::arbitrary<int>());
    RC_ASSERT(MonadLaws<StructMonad>::right_identity(fa));
}

RC_GTEST_PROP(Core_Monad_Laws, associativity, ()) {
    auto fa = pure<StructMonad>(*rc::gen::arbitrary<int>());
    auto f = [](int x) -> StructMonad<int> { return pure<StructMonad>(x / 2); };
    auto g = [](int x) -> StructMonad<String> {
        return pure<StructMonad>(std::to_string(x));
    };
    RC_ASSERT(MonadLaws<StructMonad>::associativity(fa, f, g));
}
