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

TEST(Core_Applicative, adds_pure_to_apply) {
    static_assert(kernel::traits::is_applicative<Id>);
    using Instance = fp::core::Applicative<Id>;
    auto ff = Instance::pure(triple);
    auto fa = Instance::pure(14);
    auto result = Instance::ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 42);
}

RC_GTEST_PROP(Core_Applicative_Laws, identity_on_ints, ()) {
    auto fa = pure<Id>(*rc::gen::arbitrary<int>());
    RC_ASSERT(ApplicativeLaws<Id>::identity(fa));
}

RC_GTEST_PROP(Core_Applicative_Laws, identity_on_strings, ()) {
    auto a = *rc::gen::arbitrary<String>();
    auto fa = pure<Id>(a);
    RC_ASSERT(ApplicativeLaws<Id>::identity(fa));
}

RC_GTEST_PROP(Core_Applicative_Laws, homomorphism, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(ApplicativeLaws<Id>::homomorphism(triple, a));
}

RC_GTEST_PROP(Core_Applicative_Laws, interchange, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    auto ff = pure<Id>(triple);
    RC_ASSERT(ApplicativeLaws<Id>::interchange(ff, a));
}

RC_GTEST_PROP(Core_Applicative_Laws, composition, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    auto ff = pure<Id>(triple);
    auto fg = pure<Id>(square);
    auto fa = pure<Id>(a);
    RC_ASSERT(ApplicativeLaws<Id>::composition(ff, fg, fa));
}

RC_GTEST_PROP(Core_Applicative_Laws, fmap_agrees_with_ap_of_pure, ()) {
    auto cents = pure<Id>(*rc::gen::arbitrary<int>());
    RC_ASSERT(ApplicativeLaws<Id>::fmap_consistency(formatPrice, cents));
}
