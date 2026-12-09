/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_MONAD_H
#define __FP_KERNEL_TRAITS_IS_MONAD_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  // FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

#include <fp/core/monad.h>
#include <fp/data/types.h>
#include <fp/internal/meta/kleisli.h>
#include <fp/kernel/traits/is_applicative.h>

#include <concepts>

namespace fp::kernel::traits {

namespace __backend {
    template <template <typename> typename F>
    struct unit_to_string {
        // @sig: operator() :: Unit -> F<String>
        auto operator()(data::Unit) const -> F<data::String>;
    };
}  // namespace __backend

template <template <typename> typename F>
concept IsMonad =
  IsApplicative<F>
  && internal::meta::kleisli::is_kleisli_arrow<
    F, __backend::unit_to_string<F>, data::Unit>
  && requires(
    F<data::Unit> fa, __backend::unit_to_string<F> f
  ) {
         {
             core::Monad<F>::flatMap(f)(fa)
         } -> std::same_as<F<data::String>>;
     };

}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_MONAD_H
