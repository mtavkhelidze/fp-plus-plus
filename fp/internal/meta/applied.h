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
#include <type_traits>

namespace fp::internal::meta::applied {

namespace __internal {
    template <typename>
    struct _applied_arity : std::integral_constant<std::size_t, 0> {};

    template <template <typename...> typename F, typename... Args>
    struct _applied_arity<F<Args...>>
        : std::integral_constant<std::size_t, sizeof...(Args)> {};

    template <typename>
    struct _type_class_unary_template;

    template <template <typename> typename F, typename A>
    struct _type_class_unary_template<F<A>> {
        template <typename X>
        using type = F<X>;
    };

    template <typename A>
    struct unary_template_type {
        template <typename X>
        using type = typename _type_class_unary_template<
          std::decay_t<A>>::template type<X>;
    };

    template <typename T>
    struct _is_tuple : std::false_type {};

    template <typename... Ts>
    struct _is_tuple<data::Tuple<Ts...>> : std::true_type {};
}  // namespace __internal

/// Count the outer type arguments of F<Args...>, including defaulted ones.
template <typename FA>
inline constexpr std::size_t applied_arity =
  __internal::_applied_arity<std::decay_t<FA>>::value;

template <typename FA>
inline constexpr bool is_applied = applied_arity<FA> > 0;

template <typename FA>
inline constexpr bool is_unary_applied = applied_arity<FA> == 1;

template <typename FA>
inline constexpr bool is_binary_applied = applied_arity<FA> == 2;

template <typename T>
inline constexpr bool is_tuple = __internal::_is_tuple<std::decay_t<T>>::value;

}  // namespace fp::internal::meta::applied

#endif  // __FP_INTERNAL_META_APPLIED_H
