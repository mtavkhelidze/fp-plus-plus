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

template <template <typename> typename F>
inline constexpr bool is_applicative =
  IsFunctor<F>
  && IsWithPure<F>
  && requires(
    F<data::Unit> fa, F<decltype([](data::Unit a) -> auto { return a; })> ff
  ) { core::Applicative<F>::ap(ff)(fa); };

template <template <typename> typename F>
concept IsApplicative = is_applicative<F>;

template <typename FA>
concept HasAp =
  HasMap<FA>
  && requires(
    FA fa,
    internal::meta::rebind<FA, std::remove_const_t<decltype(ops::identity)>> ff
  ) { fa.ap(ff); };

}  // namespace fp::kernel::traits
#endif  // __FP_KERNEL_TRAITS_IS_APPLICATIVE_H
