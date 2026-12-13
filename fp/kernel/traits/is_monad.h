/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_MONAD_H
#define __FP_KERNEL_TRAITS_IS_MONAD_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/monad.h>
#include <fp/data/types.h>
#include <fp/internal/meta/inner_type.h>
#include <fp/internal/meta/instance.h>
#include <fp/internal/meta/kleisli.h>
#include <fp/kernel/traits/is_applicative.h>

#include <concepts>

namespace fp::kernel::traits {

namespace __internal {
    template <
      typename FA,
      bool = internal::meta::instance::is_unary_instance<FA>>
    struct flat_map_witness {};

    template <typename FA>
    struct flat_map_witness<FA, true> {
        using A = internal::meta::inner_type::inner_type<FA>;

        // @sig: operator() :: A -> FA
        auto operator()(const A&) const -> FA;
    };

    template <template <typename> typename F>
    struct unit_to_string {
        // @sig: operator() :: Unit -> F<String>
        auto operator()(data::Unit) const -> F<data::String>;
    };
}  // namespace __internal

template <template <typename> typename F>
concept IsMonad =
  IsApplicative<F>
  && internal::meta::kleisli::
    is_kleisli_arrow<F, __internal::unit_to_string<F>, data::Unit>
  && requires(F<data::Unit> fa, __internal::unit_to_string<F> f) {
         { core::Monad<F>::flatMap(f)(fa) } -> std::same_as<F<data::String>>;
     };

template <typename FA>
concept HasFlatMap = internal::meta::instance::is_unary_instance<FA>
                  && requires(FA fa, __internal::flat_map_witness<FA> f) {
                         { fa.flatMap(f) } -> std::same_as<FA>;
                     };

}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_MONAD_H
