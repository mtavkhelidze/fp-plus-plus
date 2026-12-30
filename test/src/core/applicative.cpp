/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::laws;
using namespace fp::test;

TEST(Core_Applicative, adds_pure_to_apply) {
    static_assert(kernel::traits::is_applicative<StructApplicative>);
    using Instance = Applicative<StructApplicative>;
    auto ff = Instance::pure(triple);
    auto fa = Instance::pure(14);
    auto result = Instance::ap(ff)(fa);
    static_assert(std::is_same_v<decltype(result), StructApplicative<int>>);
    EXPECT_EQ(extract(result), 42);
}

// Law 1: Identity — stack and box
RC_GTEST_PROP(Core_Applicative_Laws, identity_stack_storage, ()) {
    auto fa = pure<StructApplicative>(*rc::gen::arbitrary<int>());
    RC_ASSERT(ApplicativeLaws<StructApplicative>::identity(fa));
}

RC_GTEST_PROP(Core_Applicative_Laws, identity_box_storage, ()) {
    auto a = *rc::gen::arbitrary<String>();
    auto fa = pure<StructApplicative>(a);
    RC_ASSERT(ApplicativeLaws<StructApplicative>::identity(fa));
}

// Law 2: Homomorphism
RC_GTEST_PROP(Core_Applicative_Laws, homomorphism, ()) {
    auto a = *rc::gen::arbitrary<int>();
    RC_ASSERT(ApplicativeLaws<StructApplicative>::homomorphism(triple, a));
}

// Law 3: Interchange
RC_GTEST_PROP(Core_Applicative_Laws, interchange, ()) {
    auto a = *rc::gen::arbitrary<int>();
    auto ff = pure<StructApplicative>(triple);
    RC_ASSERT(ApplicativeLaws<StructApplicative>::interchange(ff, a));
}

// Law 4: Composition
RC_GTEST_PROP(Core_Applicative_Laws, composition, ()) {
    auto a = *rc::gen::arbitrary<int>();
    auto ff = pure<StructApplicative>(triple);
    auto fg = pure<StructApplicative>(square);
    auto fa = pure<StructApplicative>(a);
    RC_ASSERT(ApplicativeLaws<StructApplicative>::composition(ff, fg, fa));
}
