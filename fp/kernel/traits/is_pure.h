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
#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/cast.h>

#include <concepts>
#include <utility>

namespace fp::kernel::traits {
namespace __internal {
    template <typename FA>
    using __payload = internal::meta::applied::
      type_arg<FA, internal::meta::applied::applied_arity<FA>>;

    template <typename FA>
    inline constexpr bool __has_extract = requires(const FA& fa) {
        { FA::extract(fa) } -> std::same_as<const __payload<FA>&>;
    };

    template <typename FA, typename T>
    inline constexpr bool __has_pure = requires {
        { FA::pure(std::declval<T>()) } -> std::same_as<FA>;
    };
}  // namespace __internal

// Check the payload before instantiating a context that cannot store it.
template <typename FA>
inline constexpr bool has_extract = requires {
    requires internal::meta::IsFPValue<__internal::__payload<FA>>
               && __internal::__has_extract<FA>;
};

template <typename FA>
concept HasExtract = internal::meta::IsFPValue<__internal::__payload<FA>>
                  && __internal::__has_extract<FA>;

template <typename FA, typename T = __internal::__payload<FA>>
inline constexpr bool has_pure = requires {
    requires internal::meta::IsFPValue<__internal::__payload<FA>>
               && __internal::__has_pure<FA, T>;
};

template <typename FA, typename T = __internal::__payload<FA>>
concept HasPure = internal::meta::IsFPValue<__internal::__payload<FA>>
               && __internal::__has_pure<FA, T>;

template <template <typename...> typename F>
inline constexpr bool is_with_pure =
  requires { requires HasPure<F<data::Unit>, data::Unit>; };

template <template <typename...> typename F>
concept IsWithPure = HasPure<F<data::Unit>, data::Unit>;
}  // namespace fp::kernel::traits
#endif  // __FP_KERNEL_TRAITS_IS_PURE_H
