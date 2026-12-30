/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <functional>
#include <type_traits>
#include <utility>

namespace fp::test {
template <typename A>
struct Reading {
    A value;
};
}  // namespace fp::test

namespace fp::core {
template <>
struct Functor<test::Reading> {
    // @sig: map :: (A -> B) -> Reading<A> -> Reading<cast<B>>
    template <typename Fn>
    static auto map(Fn&& f) {
        return [f = std::forward<Fn>(f)]<typename A>(
                 const test::Reading<A>& fa
               ) -> auto {
            return test::Reading{fp::pack(std::invoke(f, fa.value))};
        };
    }
};

template <>
struct Apply<test::Reading> {
    // @sig: ap :: Reading<A -> B> -> Reading<A> -> Reading<cast<B>>
    template <typename Fn>
    static auto ap(const test::Reading<Fn>& ff) {
        return Functor<test::Reading>::map(ff.value);
    }
};
}  // namespace fp::core

TEST(Core_Apply, free_ap_needs_neither_pure_nor_extract) {
    using namespace fp::kernel::traits;
    using fp::test::Reading;

    static_assert(is_apply<Reading>);
    static_assert(!is_applicative<Reading>);
    static_assert(!has_pure<Reading<int>>);
    static_assert(!has_extract<Reading<int>>);
    static_assert(!has_ap<Reading<int>>);

    auto classify = [](int c) -> auto { return c <= 0 ? "freezing" : "warm"; };
    auto result = fp::ap(Reading{classify})(Reading{-3});
    static_assert(std::is_same_v<decltype(result), Reading<fp::String>>);
    EXPECT_EQ(result.value, "freezing");
}

TEST(Core_Apply, map2_combines_existing_readings_without_pure) {
    using fp::test::Reading;
    auto add = [](int x) -> auto {
        return [x](int y) -> int { return x + y; };
    };
    auto result = fp::map2(add)(Reading{10})(Reading{32});
    static_assert(std::is_same_v<decltype(result), Reading<int>>);
    EXPECT_EQ(result.value, 42);
}
