/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <cstddef>
#include <functional>
#include <string>
#include <type_traits>

namespace fp::test {
template <typename A>
struct OpaqueFunctor {
    A value;
};
}  // namespace fp::test

namespace fp::core {
template <>
struct Functor<test::OpaqueFunctor> {
    // @sig: map :: (A -> B, OpaqueFunctor<A>) -> OpaqueFunctor<cast<B>>
    template <typename Fn, typename A>
    static auto map(const Fn& f, const test::OpaqueFunctor<A>& fa) {
        return test::OpaqueFunctor{fp::pack(std::invoke(f, fa.value))};
    }
};
}  // namespace fp::core

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::laws;
using namespace fp::test;

TEST(Core_Functor, requires_a_map_instance) {
    static_assert(is_functor<Id>);
    static_assert(!is_functor<F>);
    static_assert(!is_functor<Pair>);
}

TEST(Core_Functor, custom_instance_needs_neither_pure_nor_extract) {
    static_assert(is_functor<OpaqueFunctor>);
    static_assert(!is_pointed<OpaqueFunctor>);
    static_assert(!is_copointed<OpaqueFunctor>);
    static_assert(!is_apply<OpaqueFunctor>);

    auto result = fmap(halve)(OpaqueFunctor{21});
    static_assert(std::is_same_v<decltype(result), OpaqueFunctor<double>>);
    EXPECT_EQ(result.value, 10.5);
}

RC_GTEST_PROP(Core_Functor_Laws, identity_on_ints, ()) {
    auto a = *rc::gen::arbitrary<int>();
    auto fa = pure<Id>(a);
    RC_ASSERT(FunctorLaws<Id>::identity(fa));
}

RC_GTEST_PROP(Core_Functor_Laws, identity_on_strings, ()) {
    auto a = *rc::gen::arbitrary<String>();
    auto fa = pure<Id>(a);
    RC_ASSERT(FunctorLaws<Id>::identity(fa));
}

RC_GTEST_PROP(Core_Functor_Laws, composition_on_ints, ()) {
    auto a = *rc::gen::inRange(-1000, 1001);
    auto fa = pure<Id>(a);
    auto f = [](int x) -> int { return x + 1; };
    auto g = [](int x) -> int { return x * 2; };
    RC_ASSERT(FunctorLaws<Id>::composition(fa, f, g));
}

RC_GTEST_PROP(Core_Functor_Laws, composition_on_strings, ()) {
    auto a = *rc::gen::arbitrary<String>();
    auto fa = pure<Id>(a);
    auto f = [](const String& x) -> String { return x + "1"; };
    auto g = [](const String& x) -> String { return x + "2"; };
    RC_ASSERT(FunctorLaws<Id>::composition(fa, f, g));
}

RC_GTEST_PROP(Core_Functor_Laws, composition_changes_type_twice, ()) {
    auto fa = pure<Id>(*rc::gen::arbitrary<int>());
    auto f = [](int x) -> String { return std::to_string(x); };
    auto g = [](const String& s) -> std::size_t { return s.size(); };
    RC_ASSERT(FunctorLaws<Id>::composition(fa, f, g));
}
