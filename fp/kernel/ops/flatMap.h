/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_FLATMAP_H
#define __FP_KERNEL_OPS_FLATMAP_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/monad.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_applicative.h>

#include <utility>

namespace fp::kernel::ops {

// @sig: flatMap :: Monad F => (A -> F<B>) -> F<A> -> F<B>
constexpr auto flatMap = []<typename Fn>(Fn&& f) -> auto {
    return
      [f = std::forward<Fn>(f)]<template <typename> typename F, typename A>(
        const F<A>& fa
      ) -> decltype(auto)
          requires(
            kernel::traits::IsApplicative<F>
            && internal::meta::kleisli::is_kleisli_arrow<F, Fn, A>
          )
    { return core::Monad<F>::flatMap(f)(fa); };
};

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_FLATMAP_H
