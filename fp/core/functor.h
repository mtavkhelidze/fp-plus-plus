/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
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

namespace fp::core {

template <template <typename...> typename F>
struct Functor;

template <template <typename...> typename F>
// The default implementation requires storage. Some specialised typees might
// not have this requirement.
    requires kernel::traits::IsWithPure<F>
struct Functor<F> {
    // @sig: map :: (A -> B, F<A>) -> F<cast<B>>
    template <
      typename Fn,
      typename A,
      typename B = internal::meta::arrow::arrow_result<Fn, A>>
        requires kernel::traits::HasExtract<F<A>>
              && kernel::traits::HasPure<F<internal::meta::cast<B>>, B>
    static auto map(const Fn& f, const F<A>& fa) {
        return F<internal::meta::cast<B>>::pure(
          std::invoke(f, F<A>::extract(fa))
        );
    }
};
}  // namespace fp::core
#endif  // __FP_CORE_FUNCTOR_H
