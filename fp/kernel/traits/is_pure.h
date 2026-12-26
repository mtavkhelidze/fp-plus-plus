/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_PURE_H
#define __FP_KERNEL_TRAITS_IS_PURE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/data/types.h>
#include <fp/internal/meta/meta.h>

#include <concepts>

namespace fp::kernel::traits {
template <template <typename> typename F>
inline constexpr bool is_with_pure =
  requires(data::Unit a) { F<data::Unit>::pure(a); };

template <template <typename> typename F>
concept IsWithPure = is_with_pure<F>;

template <typename FA>
concept HasExtract = requires(FA fa) {
    {
        FA::extract(fa)
    } -> std::same_as<const internal::meta::applied::type_arg<
      FA, internal::meta::applied::applied_arity<FA>>&>;
};

template <typename FA>
concept HasPure =
  requires(internal::meta::applied::
             type_arg<FA, internal::meta::applied::applied_arity<FA>> arg) {
      { FA::pure(arg) } -> std::same_as<FA>;
  };
}  // namespace fp::kernel::traits
#endif  // __FP_KERNEL_TRAITS_IS_PURE_H
