/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_LAWS_FUNCTOR_LAWS_H
#define __FP_LAWS_FUNCTOR_LAWS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/data/data.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/ops/ops.h>
#include <fp/kernel/traits/is_functor.h>

#include <type_traits>

namespace fp::laws {

template <template <typename> typename F>
    requires kernel::traits::IsFunctor<F>
struct FunctorLaws {
    template <typename A>
    static auto identity(const F<A>& fa) -> bool {
        decltype(auto) mapped = kernel::ops::fmap(kernel::ops::identity)(fa);
        static_assert(std::is_same_v<decltype(mapped), F<A>>);
        return kernel::ops::extract(mapped) == kernel::ops::extract(fa);
    }

    template <typename A>
    static auto composition(const F<A>& fa, auto& f, auto& g)
        requires(
          internal::meta::arrow::IsArrow<decltype(f), A>
          && internal::meta::arrow::IsArrow<
            decltype(g),
            internal::meta::arrow::arrow_result<decltype(f), A>>
        )
    {
        return kernel::ops::extract(
                 kernel::ops::fmap(g)(kernel::ops::fmap(f)(fa))
               )
            == kernel::ops::extract(kernel::ops::fmap([&](const A& x) -> auto {
                   return g(f(x));
               })(fa));
    }
};
}  // namespace fp::laws

#endif  // __FP_LAWS_FUNCTOR_LAWS_H
