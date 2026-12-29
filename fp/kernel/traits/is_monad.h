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
#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_applicative.h>

#include <concepts>

namespace fp::kernel::traits {

namespace __internal {
    template <typename FA, bool = internal::meta::applied::is_unary_applied<FA>>
    struct flat_map_witness {};

    template <typename FA>
    struct flat_map_witness<FA, true> {
        using A = internal::meta::applied::type_arg<FA>;

        // @sig: operator() :: A -> FA
        auto operator()(const A&) const -> FA;
    };

    template <template <typename> typename F>
    struct unit_to_string {
        // @sig: operator() :: Unit -> F<String>
        auto operator()(data::Unit) const -> F<data::String>;
    };

    template <template <typename> typename F>
    inline constexpr bool __has_flat_map_instance =
      requires(F<data::Unit> fa, unit_to_string<F> f) {
          { core::Monad<F>::flatMap(f)(fa) } -> std::same_as<F<data::String>>;
      };

    template <typename FA>
    inline constexpr bool __has_flat_map =
      requires(FA fa, flat_map_witness<FA> f) {
          { fa.flatMap(f) } -> std::same_as<FA>;
      };
}  // namespace __internal

template <template <typename> typename F>
inline constexpr bool is_monad =
  is_applicative<F>
  && internal::meta::kleisli::
    is_kleisli_arrow<F, __internal::unit_to_string<F>, data::Unit>
  && __internal::__has_flat_map_instance<F>;

template <template <typename> typename F>
concept IsMonad = IsApplicative<F>
               && internal::meta::kleisli::
                    IsKleisliArrow<F, __internal::unit_to_string<F>, data::Unit>
               && __internal::__has_flat_map_instance<F>;

template <typename FA>
inline constexpr bool has_flat_map =
  internal::meta::applied::is_unary_applied<FA>
  && __internal::__has_flat_map<FA>;

template <typename FA>
concept HasFlatMap =
  internal::meta::applied::IsUnaryApplied<FA> && __internal::__has_flat_map<FA>;
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_MONAD_H
