/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_LAWS_MONAD_LAWS_H
#define __FP_LAWS_MONAD_LAWS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/ops.h>

#include <type_traits>

namespace fp::laws {

template <template <typename> typename F>
struct MonadLaws {
    // @sig: left_identity :: (A -> F<B>) -> A -> Bool
    template <typename Fn, typename A>
    static auto left_identity(Fn&& f, const A& a) -> bool {
        auto lhs = kernel::ops::flatMap(f)(kernel::ops::pure<F>(a));
        auto rhs = f(a);
        return kernel::ops::extract(lhs) == kernel::ops::extract(rhs);
    }

    // @sig: right_identity :: F<A> -> Bool
    template <typename A>
    static auto right_identity(const F<A>& fa) -> bool {
        auto pure_a = [](const A& a) -> auto {
            return kernel::ops::pure<F>(a);
        };
        auto result = kernel::ops::flatMap(pure_a)(fa);
        return kernel::ops::extract(result) == kernel::ops::extract(fa);
    }

    // @sig: associativity :: F<A> -> (A -> F<B>) -> (B -> F<C>) -> Bool
    template <typename Fn, typename Gn, typename A>
    static auto associativity(const F<A>& fa, Fn&& f, Gn&& g) -> bool {
        auto lhs = kernel::ops::flatMap(g)(kernel::ops::flatMap(f)(fa));
        auto composed = [&](const A& a) -> decltype(auto) {
            return kernel::ops::flatMap(g)(f(a));
        };
        auto rhs = kernel::ops::flatMap(composed)(fa);
        return kernel::ops::extract(lhs) == kernel::ops::extract(rhs);
    }

    // @sig: fmap_consistency :: (A -> B, F<A>) -> Bool
    template <typename Fn, typename A>
    static auto fmap_consistency(const Fn& f, const F<A>& fa) -> bool {
        namespace ops = kernel::ops;
        auto by_map = ops::fmap(f);
        auto by_flat_map = ops::flatMap(ops::lift<F>(f));

        static_assert(
          std::is_same_v<decltype(by_map(fa)), decltype(by_flat_map(fa))>
        );
        return ops::extract(by_map(fa)) == ops::extract(by_flat_map(fa));
    }
};

}  // namespace fp::laws

#endif  // __FP_LAWS_MONAD_LAWS_H
