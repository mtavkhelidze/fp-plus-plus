/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_AP_H
#define __FP_KERNEL_OPS_AP_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/applicative.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_applicative.h>

#include <type_traits>
#include <utility>

namespace fp::kernel::ops {

// @sig: ap :: Applicative F => F<A -> B> -> F<A> -> F<B>
template <typename FFn>
constexpr auto ap(FFn&& ff) -> auto {
    return [ff = std::forward<FFn>(
              ff
            )]<template <typename...> typename F, typename... Args>(
             const F<Args...>& fa
           ) -> decltype(auto)
               requires requires {
                   typename internal::meta::inner_type::mapped_type<Args...>;
                   typename internal::meta::arrow::arrow_type<
                     std::remove_cvref_t<FFn>>;
               }
                     && internal::meta::arrow::is_arrow<
                          internal::meta::arrow::arrow_type<
                            std::remove_cvref_t<FFn>>,
                          internal::meta::inner_type::mapped_type<Args...>>
                     && requires(
                          const std::remove_cvref_t<FFn>& ff_arg,
                          const F<Args...>& fa_arg
                     ) { core::Applicative<F>::ap(ff_arg)(fa_arg); }
    { return core::Applicative<F>::ap(ff)(fa); };
};
}  // namespace fp::kernel::ops
#endif  // __FP_KERNEL_OPS_AP_H
