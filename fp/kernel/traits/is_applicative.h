/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_APPLICATIVE_H
#define __FP_KERNEL_TRAITS_IS_APPLICATIVE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/applicative.h>
#include <fp/data/types.h>
#include <fp/kernel/ops/identity.h>
#include <fp/kernel/traits/is_functor.h>

#include <type_traits>

namespace fp::kernel::traits {

namespace __internal {
    template <template <typename> typename F>
    inline constexpr bool __has_ap_instance = requires(
      F<data::Unit> fa, F<decltype([](data::Unit a) -> auto { return a; })> ff
    ) { core::Applicative<F>::ap(ff)(fa); };

    template <typename FA>
    inline constexpr bool __has_ap = requires(
      FA fa,
      internal::meta::rebind<FA, std::remove_const_t<decltype(ops::identity)>>
        ff
    ) { fa.ap(ff); };
}  // namespace __internal

template <template <typename> typename F>
inline constexpr bool is_applicative =
  is_functor<F> && is_with_pure<F> && __internal::__has_ap_instance<F>;

template <template <typename> typename F>
concept IsApplicative =
  IsFunctor<F> && IsWithPure<F> && __internal::__has_ap_instance<F>;

template <typename FA>
inline constexpr bool has_ap = has_map<FA> && __internal::__has_ap<FA>;

template <typename FA>
concept HasAp = HasMap<FA> && __internal::__has_ap<FA>;
}  // namespace fp::kernel::traits
#endif  // __FP_KERNEL_TRAITS_IS_APPLICATIVE_H
