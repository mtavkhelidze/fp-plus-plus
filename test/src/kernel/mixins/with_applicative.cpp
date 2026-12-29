/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Kernel_Mixins_WithApplicative, makes_applicative_with_ap) {
    static_assert(
      is_applicative<StructApplicative>, "WithApplicative must be applicative"
    );
    static_assert(
      has_ap<StructApplicative<Unit>>, "WithApplicative<A> must have .ap"
    );
}

TEST(Kernel_Mixins_WithApplicative_Ap, is_callable) {
    auto fa = pure<StructApplicative>(42);
    auto ff = pure<StructApplicative>(triple);
    ASSERT_EQ(extract(fa.ap(ff)), 42 * 3);
}

TEST(Kernel_Mixins_WithApplicative_Map2, combines_two_containers) {
    auto fa = pure<StructApplicative>(10);
    auto fb = pure<StructApplicative>(32);
    auto adder = fa.map2([](int a) -> auto {
        return [a](int b) -> auto { return a + b; };
    });
    ASSERT_EQ(extract(adder(fb)), 42);
}

TEST(Kernel_Mixins_WithApplicative_Map2, partial_application_is_reusable) {
    auto fa = pure<StructApplicative>(10);
    auto adder = fa.map2([](int a) -> auto {
        return [a](int b) -> auto { return a + b; };
    });
    ASSERT_EQ(extract(adder(pure<StructApplicative>(1))), 11);
    ASSERT_EQ(extract(adder(pure<StructApplicative>(2))), 12);
}

TEST(Kernel_Mixins_WithApplicative_Map2, combines_different_types) {
    auto fa = pure<StructApplicative>(42);
    auto ffa = fa.map2([](int a) -> auto {
        return [a](const String& b) -> auto { return b + std::to_string(a); };
    });
    auto fb = pure<StructApplicative>(String("hello"));
    auto result = ffa(fb);
    static_assert(std::is_same_v<decltype(result), StructApplicative<String>>);
    ASSERT_EQ(extract(result), "hello42");
}

TEST(Kernel_Mixins_WithApplicative_AndThen, returns_second) {
    auto fa = pure<StructApplicative>(42);
    auto fb = pure<StructApplicative>(String("hello"));
    ASSERT_EQ(extract(fa.andThen(fb)), "hello");
}

TEST(Kernel_Mixins_WithApplicative_AndThen, is_reusable) {
    auto fa = pure<StructApplicative>(42);
    ASSERT_EQ(extract(fa.andThen(pure<StructApplicative>(1))), 1);
    ASSERT_EQ(extract(fa.andThen(pure<StructApplicative>(2))), 2);
}

TEST(Kernel_Mixins_WithApplicative_Before, returns_first) {
    auto fa = pure<StructApplicative>(42);
    auto fb = pure<StructApplicative>(String("hello"));
    ASSERT_EQ(extract(fa.before(fb)), 42);
}

TEST(Kernel_Mixins_WithApplicative_Before, is_reusable) {
    auto fa = pure<StructApplicative>(42);
    ASSERT_EQ(extract(fa.before(pure<StructApplicative>(1))), 42);
    ASSERT_EQ(extract(fa.before(pure<StructApplicative>(2))), 42);
}
