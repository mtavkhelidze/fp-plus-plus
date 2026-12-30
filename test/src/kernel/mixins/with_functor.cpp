/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <functional>
#include <type_traits>
#include <utility>

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

namespace fp::test {
template <typename A>
struct OpaqueFunctor : fp::kernel::mixins::WithFunctor<OpaqueFunctor<A>> {
    A payload;

    // @sig: OpaqueFunctor :: A -> OpaqueFunctor<A>
    explicit OpaqueFunctor(A value) : payload(std::move(value)) {}
};
}  // namespace fp::test

namespace fp::core {
template <>
struct Functor<test::OpaqueFunctor> {
    // @sig: map :: (A -> B) -> OpaqueFunctor<A> -> OpaqueFunctor<B>
    template <typename Fn>
    static auto map(Fn&& f) {
        return [f = std::forward<Fn>(f)]<typename A>(
                 const test::OpaqueFunctor<A>& fa
               ) -> auto
                   requires internal::meta::arrow::IsArrow<Fn, A>
        {
            using B = internal::meta::arrow::arrow_result<Fn, A>;
            using BC = internal::meta::cast<B>;
            return test::OpaqueFunctor<BC>{std::invoke(f, fa.payload)};
        };
    }
};
}  // namespace fp::core

static_assert(is_functor<OpaqueFunctor>);
static_assert(!is_apply<OpaqueFunctor>);
static_assert(has_map<OpaqueFunctor<int>>);
static_assert(!has_pure<OpaqueFunctor<int>>);
static_assert(!has_extract<OpaqueFunctor<int>>);

TEST(Kernel_Mixins_WithFunctor, makes_functor_with_map) {
    static_assert(is_functor<StructFunctor>, "StructFunctor must be functor");
    static_assert(
      has_map<StructFunctor<Unit>>, "StructFunctor<A> must have map"
    );
}

TEST(Kernel_Mixins_WithFunctor, custom_functor_needs_neither_pure_nor_extract) {
    const OpaqueFunctor<int> val{42};
    const auto mapped = fmap([](int x) -> int { return x + 1; })(val);
    EXPECT_EQ(mapped.payload, 43);
}

TEST(Kernel_Mixins_WithFunctor, map_is_callable) {
    auto val = pure<StructFunctor>(42);
    EXPECT_EQ(42, extract(val.map(identity)));
}

TEST(Kernel_Mixins_WithFunctor, as_is_callable) {
    auto val = pure<StructFunctor>(42);
    ASSERT_EQ(extract(val.as(String("hello"))), "hello");
}

TEST(Kernel_Mixins_WithFunctor, discard_is_callable) {
    auto val = pure<StructFunctor>(42);
    ASSERT_EQ(extract(val.discard()), unit());
}

TEST(Kernel_Mixins_WithFunctor, fproduct_is_callable) {
    auto val = pure<StructFunctor>(42);
    auto result = val.fproduct([](int x) -> int { return x * 2; });
    static_assert(
      std::is_same_v<decltype(result), StructFunctor<Tuple<int, int>>>
    );
    ASSERT_EQ(std::get<0>(extract(result)), 42);
    ASSERT_EQ(std::get<1>(extract(result)), 84);
}
