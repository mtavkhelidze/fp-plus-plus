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
    template <typename>
    struct __rebind {};

    template <template <typename...> typename F, typename... Args>
    struct __rebind<F<Args...>> {
        template <typename... Replacements>
        using type = F<Replacements...>;
    };

    template <typename FA, typename FB>
    struct __same_f : std::false_type {};

    template <template <typename...> typename F, typename... As, typename... Bs>
    struct __same_f<F<As...>, F<Bs...>> : std::true_type {};
}  // namespace __internal

/*
 * Replace every type argument of F<Args...> exactly as supplied.
 * The replacement count must match the positive arity of the source,
 * including defaulted arguments.
 */
template <typename FA, typename... Args>
    requires(applied::is_applied<FA>
             && (applied::applied_arity<FA> == sizeof...(Args)))
using rebind =
  __internal::__rebind<std::remove_cvref_t<FA>>::template type<Args...>;

/*
 * Compare outer templates that take only type arguments.
 * Ignore the argument lists, their lengths and outer cv/ref qualifiers.
 */
template <typename FA, typename FB>
inline constexpr bool is_same_f =
  __internal::__same_f<std::remove_cvref_t<FA>, std::remove_cvref_t<FB>>::value;

template <typename FA, typename FB>
concept IsSameF = is_same_f<FA, FB>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_REBIND_H
