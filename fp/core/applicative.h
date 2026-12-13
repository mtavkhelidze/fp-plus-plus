/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_CORE_APPLICATIVE_H
#define __FP_CORE_APPLICATIVE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/functor.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_functor.h>

#include <functional>

namespace fp::core {

template <template <typename...> typename F>
    requires kernel::traits::IsFunctor<F>
struct Applicative {
    template <typename Fn>
    static auto ap(const F<Fn>& ff) {
        return [ff]<typename A>(const F<A>& fa) -> decltype(auto) {
            using B = internal::meta::arrow::arrow_result<Fn, A>;
            using BC = internal::meta::cast::cast<B>;
            return Functor<F>::map([&f = F<Fn>::extract(ff)](const A& a) -> BC {
                return std::invoke(f, a);
            })(fa);
        };
    }
};

}  // namespace fp::core
#endif  // __FP_CORE_APPLICATIVE_H
