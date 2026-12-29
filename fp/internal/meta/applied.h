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
    struct __applied {
        static constexpr std::size_t arity = 0;
    };

    template <template <typename...> typename F, typename... Args>
    struct __applied<F<Args...>> {
        static constexpr std::size_t arity = sizeof...(Args);
        using args = std::tuple<Args...>;
    };

    // String is an atomic value, just like int.
    template <>
    struct __applied<data::String> {
        static constexpr std::size_t arity = 0;
    };

    template <typename A>
    struct __applied<data::Vector<A>> {
        static constexpr std::size_t arity = 1;
        using args = std::tuple<A>;
    };

    template <typename A, std::size_t N>
    struct __applied<data::Array<A, N>> {
        static constexpr std::size_t arity = 1;
        using args = std::tuple<A>;
    };
}  // namespace __internal

/// Count the outer FP++ type arguments. Generic templates include defaults.
template <typename FA>
inline constexpr std::size_t applied_arity =
  __internal::__applied<std::remove_cvref_t<FA>>::arity;

template <typename FA>
inline constexpr bool is_applied = applied_arity<FA> > 0;

template <typename FA>
concept IsApplied = is_applied<FA>;

template <typename FA>
inline constexpr bool is_unary_applied = applied_arity<FA> == 1;

template <typename FA>
concept IsUnaryApplied = is_unary_applied<FA>;

template <typename FA>
inline constexpr bool is_binary_applied = applied_arity<FA> == 2;

template <typename FA>
concept IsBinaryApplied = is_binary_applied<FA>;

// Match T against F<A>, ignoring only outer cv/ref qualifiers.
template <template <typename> typename F, typename T>
inline constexpr bool is_application_of =
  requires(std::type_identity<std::remove_cvref_t<T>> t) {
      []<typename A>(std::type_identity<F<A>>) -> auto {}(t);
  };

template <template <typename> typename F, typename T>
concept IsApplicationOf = is_application_of<F, T>;

/// Select the exact Nth argument, starting at 1. Only unary types may omit N.
template <typename FA, std::size_t N = is_unary_applied<FA> ? 1 : 0>
    requires(N > 0 && N <= applied_arity<FA>)
using type_arg = std::tuple_element_t<
  N - 1,
  typename __internal::__applied<std::remove_cvref_t<FA>>::args>;

}  // namespace fp::internal::meta::applied

#endif  // __FP_INTERNAL_META_APPLIED_H
