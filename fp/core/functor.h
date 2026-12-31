/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_CORE_FUNCTOR_H
#define __FP_CORE_FUNCTOR_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/pointed.h>
#include <fp/internal/meta/arrow.h>
#include <fp/internal/meta/cast.h>
#include <fp/kernel/ops/extract.h>
#include <fp/kernel/traits/is_copointed.h>
#include <fp/kernel/traits/is_pointed.h>

#include <concepts>
#include <functional>
#include <utility>

namespace fp::core {

template <template <typename...> typename F>
struct Functor;

template <template <typename...> typename F>
    requires kernel::traits::IsPointed<F> && kernel::traits::IsCopointed<F>
struct Functor<F> {
    // @sig: map :: (A -> B, F<A>) -> F<cast<B>>
    template <
      typename Fn,
      typename A,
      typename B = internal::meta::arrow::arrow_result<Fn, A>>
        requires requires(const F<A>& fa, B&& b) {
            kernel::ops::extract(fa);
            {
                Pointed<F>::pure(std::forward<B>(b))
            } -> std::same_as<F<internal::meta::cast<B>>>;
        }
    static auto map(const Fn& f, const F<A>& fa) {
        return Pointed<F>::pure(std::invoke(f, kernel::ops::extract(fa)));
    }
};
}  // namespace fp::core
#endif  // __FP_CORE_FUNCTOR_H
