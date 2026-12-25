/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_APPLIED_H
#define __FP_INTERNAL_META_APPLIED_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/data/types.h>

#include <cstddef>
#include <tuple>
#include <type_traits>

namespace fp::internal::meta::applied {

namespace __internal {
    template <typename>
    struct _applied {
        static constexpr std::size_t arity = 0;
    };

    template <template <typename...> typename F, typename... Args>
    struct _applied<F<Args...>> {
        static constexpr std::size_t arity = sizeof...(Args);
        using args = std::tuple<Args...>;
    };

    template <typename T>
    struct _is_tuple : std::false_type {};

    template <typename... Ts>
    struct _is_tuple<data::Tuple<Ts...>> : std::true_type {};
}  // namespace __internal

/// Count the outer type arguments of F<Args...>, including defaulted ones.
template <typename FA>
inline constexpr std::size_t applied_arity =
  __internal::_applied<std::remove_cvref_t<FA>>::arity;

template <typename FA>
inline constexpr bool is_applied = applied_arity<FA> > 0;

template <typename FA>
inline constexpr bool is_unary_applied = applied_arity<FA> == 1;

template <typename FA>
inline constexpr bool is_binary_applied = applied_arity<FA> == 2;

/// Select the exact Nth argument, starting at 1. Only unary types may omit N.
template <typename FA, std::size_t N = is_unary_applied<FA> ? 1 : 0>
    requires(N > 0 && N <= applied_arity<FA>)
using type_arg = std::tuple_element_t<
  N - 1,
  typename __internal::_applied<std::remove_cvref_t<FA>>::args>;

template <typename T>
inline constexpr bool is_tuple = __internal::_is_tuple<std::decay_t<T>>::value;

}  // namespace fp::internal::meta::applied

#endif  // __FP_INTERNAL_META_APPLIED_H
