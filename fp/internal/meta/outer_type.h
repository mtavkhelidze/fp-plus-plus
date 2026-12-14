/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_OUTER_TYPE_H
#define __FP_INTERNAL_META_OUTER_TYPE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/value_type.h>

namespace fp::internal::meta::outer_type {

namespace __internal {
    template <typename T>
    struct __outer_type_struct {};

    template <template <typename...> typename F, typename... A>
    struct __outer_type_struct<F<A...>> {
        template <typename... Args>
        using f_alias = F<Args...>;
    };
}  // namespace __internal

template <typename FA>
    requires applied::is_unary_applied<FA>
using outer_type = __internal::__outer_type_struct<FA>::template f_alias<
  applied::value_type<FA>>;

}  // namespace fp::internal::meta::outer_type

#endif  //  __FP_INTERNAL_META_OUTER_TYPE_H
