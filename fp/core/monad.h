/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_CORE_MONAD_H
#define __FP_CORE_MONAD_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  //  FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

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
