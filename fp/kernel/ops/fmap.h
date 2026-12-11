/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_FMAP_H
#define __FP_KERNEL_OPS_FMAP_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  // FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

#include <fp/core/core.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_functor.h>

#include <utility>

namespace fp::kernel::ops {

namespace __backend {
    template <typename... Args>
    struct input_type;

    template <typename A>
    struct input_type<A> {
        using type = A;
    };

    template <typename L, typename A>
    struct input_type<L, A> {
        using type = A;
    };

    template <template <typename...> typename F, typename Fn, typename FA>
    concept HasFunctorMap =
      requires(Fn fn, const FA& fa) { core::Functor<F>::map(fn)(fa); };
}  // namespace __backend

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
                   Fn, typename __backend::input_type<Args...>::type>
                 && __backend::HasFunctorMap<F, decltype(f), F<Args...>>
               )
    { return core::Functor<F>::map(f)(fa); };
};

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_FMAP_H
