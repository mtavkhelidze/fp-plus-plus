/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_OTHER_TYPE_H
#define __FP_INTERNAL_META_OTHER_TYPE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/applied.h>

#include <concepts>

namespace fp::internal::meta::applied {

/// The first argument of F<L, A>, preserved when mapping over A.
template <typename FA>
    requires is_binary_applied<FA>
using other_type = __internal::argument<FA, 0>;

template <typename FA, typename L>
concept is_other_type = std::same_as<other_type<FA>, L>;

template <typename FA, typename FB>
concept is_same_other_type = std::same_as<other_type<FA>, other_type<FB>>;

}  // namespace fp::internal::meta::applied

#endif  // __FP_INTERNAL_META_OTHER_TYPE_H
