/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <cstddef>
#include <string>

using namespace fp;
using namespace fp::laws;
using namespace fp::test;

TEST(Core_Functor, default_instance_needs_no_map_method) {
    using kernel::traits::is_functor;
    static_assert(is_functor<StructWithPure>);
    static_assert(!kernel::traits::has_map<StructWithPure<int>>);
    static_assert(!is_functor<F>);
    static_assert(!is_functor<Pair>);
}

RC_GTEST_PROP(Core_Functor_Laws, identity_stack_storage, ()) {
    auto a = *rc::gen::arbitrary<int>();
    auto fa = pure<StructWithPure>(a);
    RC_ASSERT(FunctorLaws<StructWithPure>::identity(fa));
}

RC_GTEST_PROP(Core_Functor_Laws, identity_box_storage, ()) {
    auto a = *rc::gen::arbitrary<String>();
    auto fa = pure<StructWithPure>(a);
    RC_ASSERT(FunctorLaws<StructWithPure>::identity(fa));
}

RC_GTEST_PROP(Core_Functor_Laws, composition_stack_storage, ()) {
    auto a = *rc::gen::arbitrary<int>();
    auto fa = pure<StructWithPure>(a);
    auto f = [](int x) -> int { return x + 1; };
    auto g = [](int x) -> int { return x * 2; };
    RC_ASSERT(FunctorLaws<StructWithPure>::composition(fa, f, g));
}

RC_GTEST_PROP(Core_Functor_Laws, composition_box_storage, ()) {
    auto a = *rc::gen::arbitrary<String>();
    auto fa = pure<StructWithPure>(a);
    auto f = [](const String& x) -> String { return x + "1"; };
    auto g = [](const String& x) -> String { return x + "2"; };
    RC_ASSERT(FunctorLaws<StructWithPure>::composition(fa, f, g));
}

// composition with type change — A → B → C, not A → A → A
RC_GTEST_PROP(Core_Functor_Laws, composition_type_change, ()) {
    auto fa = pure<StructWithPure>(*rc::gen::arbitrary<int>());
    auto f = [](int x) -> String { return std::to_string(x); };
    auto g = [](const String& s) -> std::size_t { return s.size(); };
    RC_ASSERT(FunctorLaws<StructWithPure>::composition(fa, f, g));
}
