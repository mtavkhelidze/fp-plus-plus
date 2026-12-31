/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::laws;
using namespace fp::test;

TEST(Kernel_Ops_Compose, applies_stages_from_right_to_left) {
    auto program = compose(
      fmap(withId(42)), fproduct(formatPrice), fmap(square), pure<Id, int>
    );

    auto result = program(200);
    using Entry = Tuple<int, Tuple<int, String>>;
    static_assert(std::is_same_v<decltype(result), Id<Entry>>);
    auto [id, pair] = extract(result);
    auto [cents, formatted] = pair;
    ASSERT_EQ(id, 42);
    ASSERT_EQ(cents, 40000);
    ASSERT_EQ(formatted, String("$400.0"));
}

RC_GTEST_PROP(Kernel_Ops_Compose_Laws, left_identity, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(ComposeLaws::left_identity(square, a));
}

RC_GTEST_PROP(Kernel_Ops_Compose_Laws, right_identity, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(ComposeLaws::right_identity(square, a));
}

RC_GTEST_PROP(Kernel_Ops_Compose_Laws, associativity, ()) {
    auto i = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(ComposeLaws::associativity(withId(42), formatPrice, square, i));
}

RC_GTEST_PROP(Kernel_Ops_Compose_Laws, variadic_consistency, ()) {
    auto i = *rc::gen::inRange(-1000, 1001);
    RC_ASSERT(ComposeLaws::variadic(withId(42), formatPrice, square, i));
}
