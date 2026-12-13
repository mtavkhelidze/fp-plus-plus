/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_CORE_MONAD_H
#define __FP_CORE_MONAD_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/extract.h>
#include <fp/kernel/traits/is_applicative.h>

#include <functional>
#include <utility>

namespace fp::core {

template <template <typename> typename F>
    requires kernel::traits::IsApplicative<F>
struct Monad {
    // @sig: flatMap :: (A -> F<B>) -> F<A> -> F<B>
    template <typename Fn>
    static auto flatMap(Fn&& f) {
        return [f = std::forward<Fn>(f)]<typename A>(
                 const F<A>& fa
               ) -> decltype(auto) {
            return std::invoke(f, kernel::ops::extract(fa));
        };
    }
};

}  // namespace fp::core

#endif  // __FP_CORE_MONAD_H
