/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_MIXINS_WITH_MONAD_H
#define __FP_KERNEL_MIXINS_WITH_MONAD_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/kernel/mixins/with_applicative.h>
#include <fp/kernel/mixins/with_functor.h>
#include <fp/kernel/ops/flatMap.h>

namespace fp::kernel::mixins::monad {

template <typename FA>
struct WithMonad
    : fp::kernel::mixins::functor::WithFunctor<FA>
    , fp::kernel::mixins::applicative::WithApplicative<FA> {
    // @sig: F<A>.flatMap :: (A -> F<B>) -> F<B>
    template <typename Fn>
    auto flatMap(Fn&& f) const -> decltype(auto) {
        return kernel::ops::flatMap(std::forward<Fn>(f))(
          static_cast<FA const&>(*this)
        );
    }
};

}  // namespace fp::kernel::mixins::monad

#endif  // __FP_KERNEL_MIXINS_WITH_MONAD_H
