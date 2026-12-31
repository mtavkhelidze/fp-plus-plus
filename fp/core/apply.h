/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_CORE_APPLY_H
#define __FP_CORE_APPLY_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/functor.h>
#include <fp/kernel/ops/extract.h>
#include <fp/kernel/traits/is_functor.h>

namespace fp::core {
template <template <typename...> typename F>
    requires kernel::traits::IsFunctor<F>
struct Apply {
    // @sig: ap :: F<A -> B> -> F<A> -> F<B>
    template <typename Fn>
        requires requires(const F<Fn>& ff) { kernel::ops::extract(ff); }
    static auto ap(const F<Fn>& ff) {
        return [ff]<typename A>(const F<A>& fa) -> decltype(auto) {
            return Functor<F>::map(kernel::ops::extract(ff), fa);
        };
    }
};
}  // namespace fp::core

#endif  // __FP_CORE_APPLY_H
