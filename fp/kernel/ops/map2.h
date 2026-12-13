/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_MAP2_H
#define __FP_KERNEL_OPS_MAP2_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/ap.h>
#include <fp/kernel/ops/fmap.h>

namespace fp::kernel::ops {

// @sig: map2 :: Applicative F => (A -> B -> C) -> F<A> -> F<B> -> F<C>
template <typename Fn>
constexpr auto map2(Fn&& f) -> auto {
    return
      [f = std::forward<Fn>(f)]<template <typename> typename F, typename A>(
        const F<A>& fa
      ) -> auto { return fp::kernel::ops::ap(fp::kernel::ops::fmap(f)(fa)); };
}

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_MAP2_H
