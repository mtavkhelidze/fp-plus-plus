/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Kernel_Mixins_WithApply, method_syntax_is_optional) {
    static_assert(is_apply<NoMethods>);
    static_assert(!has_ap<NoMethods<Unit>>);
    static_assert(has_ap<Id<Unit>>);
}

TEST(Kernel_Mixins_WithApply, ap_takes_the_value_as_receiver) {
    const auto fa = pure<Id>(425);
    const auto ff = pure<Id>(formatPrice);

    auto result = fa.ap(ff);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), extract(ap(ff)(fa)));
}

TEST(Kernel_Mixins_WithApply, map2_and_zipWith_keep_argument_order) {
    const auto fa = pure<Id>(50);
    const auto fb = pure<Id>(8);
    auto sub = [](int a) { return [a](int b) { return a - b; }; };

    EXPECT_EQ(extract(fa.map2(sub)(fb)), extract(map2(sub)(fa)(fb)));
    EXPECT_EQ(extract(fa.zipWith(sub)(fb)), extract(zipWith(sub)(fa)(fb)));
}

TEST(Kernel_Mixins_WithApply, product_and_zip_match_the_free_calls) {
    const auto fa = pure<Id>(42);
    const auto fb = pure<Id>("north");

    EXPECT_EQ(extract(fa.product(fb)), extract(product(fa)(fb)));
    EXPECT_EQ(extract(fa.zip(fb)), extract(zip(fa)(fb)));
}

TEST(Kernel_Mixins_WithApply, andThen_and_before_match_the_free_calls) {
    const auto fa = pure<Id>(42);
    const auto fb = pure<Id>("north");

    EXPECT_EQ(extract(fa.andThen(fb)), extract(andThen(fa)(fb)));
    EXPECT_EQ(extract(fa.before(fb)), extract(before(fa)(fb)));
}
