/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_INNER_TYPE_H
#define __FP_INTERNAL_META_INNER_TYPE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/instance.h>

#include <concepts>
#include <type_traits>

namespace fp::internal::meta::inner_type {

namespace __internal {
    template <typename F>
    struct _extract_inner_type {};

    template <template <typename> typename F, typename A>
    struct _extract_inner_type<F<A>> {
        using type = std::decay_t<A>;
    };

    template <typename... Args>
    struct _mapped_type;

    template <typename A>
    struct _mapped_type<A> {
        using type = std::decay_t<A>;
    };

    template <typename L, typename A>
    struct _mapped_type<L, A> {
        using type = std::decay_t<A>;
    };

}  // namespace __internal

/// If given F<A>, access A
template <typename F>
    requires instance::is_unary_instance<F>
using inner_type =
  typename __internal::_extract_inner_type<std::decay_t<F>>::type;

/// If given one or two type arguments, access the mapped type
template <typename... Args>
using mapped_type = typename __internal::_mapped_type<Args...>::type;

template <typename F, typename A>
    requires instance::is_unary_instance<F>
inline constexpr bool is_inner_type = std::same_as<inner_type<F>, A>;

template <typename FA, typename FB>
    requires(instance::is_unary_instance<FA> && instance::is_unary_instance<FB>)
inline constexpr bool is_same_inner_type =
  std::same_as<inner_type<std::decay_t<FA>>, inner_type<std::decay_t<FB>>>;

}  // namespace fp::internal::meta::inner_type

#endif  // __FP_INTERNAL_META_INNER_TYPE_H
