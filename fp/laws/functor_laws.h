/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_LAWS_FUNCTOR_LAWS_H
#define __FP_LAWS_FUNCTOR_LAWS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/ops.h>

#include <type_traits>

namespace fp::laws {

template <template <typename> typename F>
struct FunctorLaws {
    template <typename A>
    static auto identity(const F<A>& fa) -> bool {
        decltype(auto) mapped = kernel::ops::fmap(kernel::ops::identity)(fa);
        static_assert(std::is_same_v<decltype(mapped), F<A>>);
        return kernel::ops::extract(mapped) == kernel::ops::extract(fa);
    }

    template <typename A, typename Fn, typename Gn>
    static auto composition(const F<A>& fa, const Fn& f, const Gn& g) -> bool {
        namespace ops = kernel::ops;
        auto steps = ops::fmap(g)(ops::fmap(f)(fa));
        auto combined = ops::fmap(ops::pipe(f, g))(fa);
        return ops::extract(steps) == ops::extract(combined);
    }
};
}  // namespace fp::laws

#endif  // __FP_LAWS_FUNCTOR_LAWS_H
