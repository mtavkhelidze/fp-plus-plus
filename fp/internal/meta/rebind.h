/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_REBIND_H
#define __FP_INTERNAL_META_REBIND_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/applied.h>

#include <type_traits>

namespace fp::internal::meta {

namespace __internal {
    template <typename F>
    struct __rebind_instance {};

    template <template <typename...> typename F, typename... Args>
    struct __rebind_instance<F<Args...>> {
        template <typename... Replacements>
        using type = F<std::decay_t<Replacements>...>;
    };

    template <typename FA, typename FB>
    struct __is_same_F : std::false_type {};

    template <template <typename...> typename F, typename... As, typename... Bs>
    struct __is_same_F<F<As...>, F<Bs...>> : std::true_type {};
}  // namespace __internal

/// Replace all arguments of F<Args...> while preserving its arity.
template <typename FA, typename... Args>
    requires(applied::is_applied<FA>
             && applied::applied_arity<FA>
             == sizeof...(Args))
using rebind =
  __internal::__rebind_instance<std::decay_t<FA>>::template type<Args...>;

/// Compare the outer type constructors, ignoring their argument lists.
template <typename FA, typename FB>
inline constexpr bool is_same_f =
  __internal::__is_same_F<std::decay_t<FA>, std::decay_t<FB>>::value;

template <typename FA, typename FB>
concept IsSameF = is_same_f<FA, FB>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_REBIND_H
