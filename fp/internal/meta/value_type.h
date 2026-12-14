/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_VALUE_TYPE_H
#define __FP_INTERNAL_META_VALUE_TYPE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/applied.h>

#include <concepts>

namespace fp::internal::meta::applied {

/// The value mapped by F<A> or a right-biased F<L, A>.
template <typename FA>
    requires(is_unary_applied<FA> || is_binary_applied<FA>)
using value_type = __internal::argument<FA, applied_arity<FA> - 1>;

template <typename FA, typename A>
concept is_value_type = std::same_as<value_type<FA>, A>;

template <typename FA, typename FB>
concept is_same_value_type = std::same_as<value_type<FA>, value_type<FB>>;

}  // namespace fp::internal::meta::applied

#endif  // __FP_INTERNAL_META_VALUE_TYPE_H
