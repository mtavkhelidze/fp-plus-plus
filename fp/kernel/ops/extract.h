/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_OPS_EXTRACT_H
#define __FP_KERNEL_OPS_EXTRACT_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/copointed.h>
#include <fp/internal/meta/cast.h>
#include <fp/kernel/traits/is_copointed.h>

#include <concepts>

namespace fp::kernel::ops {

// @sig: extract :: Copointed F => F<A> -> A
inline constexpr auto extract =
  []<template <typename> typename F, internal::meta::IsFPValue A>(
    const F<A>& fa
  ) -> const A&
    requires traits::IsCopointed<F> && requires {
        { core::Copointed<F>::extract(fa) } -> std::same_as<const A&>;
    }
{ return core::Copointed<F>::extract(fa); };

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_EXTRACT_H
