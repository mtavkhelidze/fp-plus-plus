/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_FMAP_H
#define __FP_KERNEL_OPS_FMAP_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/core.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_functor.h>

#include <utility>

namespace fp::kernel::ops {

// @sig: fmap :: WithPure F => (A -> B) -> F<A>-> F<B>
constexpr auto fmap = []<typename Fn>(Fn&& f) -> auto {
    return [f = std::forward<Fn>(
              f
            )]<template <typename...> typename F, typename... Args>(
             const F<Args...>& fa
           ) -> decltype(auto)
               requires(
                 (internal::meta::instance::instance_arity<F<Args...>>
                  == 1
                  || internal::meta::instance::instance_arity<F<Args...>>
                  == 2)
                 && internal::meta::arrow::is_arrow<
                   Fn, internal::meta::inner_type::mapped_type<Args...>>
                 && kernel::traits::IsFunctor<F>
               )
    { return core::Functor<F>::map(f)(fa); };
};

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_FMAP_H
