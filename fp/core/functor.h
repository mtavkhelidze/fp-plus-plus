/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_CORE_FUNCTOR_H
#define __FP_CORE_FUNCTOR_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/arrow.h>
#include <fp/internal/meta/cast.h>
#include <fp/kernel/traits/is_pure.h>

#include <functional>
#include <utility>

namespace fp::core {

template <template <typename...> typename F>
struct Functor {
    // @sig: map :: WithPure F => (A -> B)-> F<A> -> F<B>
    template <typename Fn>
    static auto map(Fn&& f)
        requires kernel::traits::IsWithPure<F>
    {
        return [f = std::forward<Fn>(f)]<typename A>(
                 const F<A>& fa
               ) -> decltype(auto) {
            using B = internal::meta::arrow::arrow_result<Fn, A>;
            using BC = internal::meta::cast::cast<B>;
            return F<BC>::pure(std::invoke(f, F<A>::extract(fa)));
        };
    }
};
}  // namespace fp::core
#endif  // __FP_CORE_FUNCTOR_H
