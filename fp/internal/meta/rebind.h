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
    struct __is_same_f : std::false_type {};

    template <template <typename> typename F, typename A, typename B>
    struct __is_same_f<F<A>, F<B>> : std::true_type {};
}  // namespace __internal

/// Replace all arguments of F<Args...> while preserving its arity.
template <typename FA, typename... Args>
    requires(applied::is_applied<FA>
             && applied::applied_arity<FA>
             == sizeof...(Args))
using rebind =
  __internal::__rebind_instance<std::decay_t<FA>>::template type<Args...>;

template <typename FA, typename FB>
concept is_same_f =
  __internal::__is_same_f<std::decay_t<FA>, std::decay_t<FB>>::value;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_REBIND_H
