/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <string>

using namespace fp;
using namespace fp::laws;

static_assert(kernel::traits::is_monad<Id>);

RC_GTEST_PROP(Core_Monad_Laws, left_identity, ()) {
    const auto a = *rc::gen::arbitrary<int>();
    auto f = [](int x) -> Id<String> { return pure<Id>(std::to_string(x)); };
    RC_ASSERT(MonadLaws<Id>::left_identity(f, a));
}

RC_GTEST_PROP(Core_Monad_Laws, right_identity, ()) {
    auto fa = pure<Id>(*rc::gen::arbitrary<int>());
    RC_ASSERT(MonadLaws<Id>::right_identity(fa));
}

RC_GTEST_PROP(Core_Monad_Laws, associativity, ()) {
    auto fa = pure<Id>(*rc::gen::arbitrary<int>());
    auto f = [](int x) -> Id<int> { return pure<Id>(x / 2); };
    auto g = [](int x) -> Id<String> { return pure<Id>(std::to_string(x)); };
    RC_ASSERT(MonadLaws<Id>::associativity(fa, f, g));
}

RC_GTEST_PROP(Core_Monad_Laws, fmap_agrees_with_flat_map_of_lift, ()) {
    auto length = [](const String& s) { return s.size(); };
    auto text = pure<Id>(*rc::gen::arbitrary<String>());
    RC_ASSERT(MonadLaws<Id>::fmap_consistency(length, text));
}
