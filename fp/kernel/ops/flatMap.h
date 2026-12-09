/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_FLATMAP_H
#define __FP_KERNEL_OPS_FLATMAP_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  // FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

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
