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

#include <fp/data/types.h>
#include <fp/internal/meta/applied.h>

#include <cstddef>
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

    template <typename A>
    struct __rebind<data::Vector<A>> {
        template <typename B>
        using type = data::Vector<B>;
    };

    template <typename A, std::size_t N>
    struct __rebind<data::Array<A, N>> {
        template <typename B>
        using type = data::Array<B, N>;
    };

    template <typename FA, typename FB>
    struct __same_f : std::false_type {};

    // Only compare the underlying template when both argument lists are intact.
    template <template <typename...> typename F, typename... As, typename... Bs>
        requires(
          (applied::applied_arity<F<As...>> == sizeof...(As))
          && (applied::applied_arity<F<Bs...>> == sizeof...(Bs))
        )
    struct __same_f<F<As...>, F<Bs...>> : std::true_type {};

    template <typename A, typename B>
    struct __same_f<data::Vector<A>, data::Vector<B>> : std::true_type {};

    template <typename A, typename B, std::size_t N>
    struct __same_f<data::Array<A, N>, data::Array<B, N>> : std::true_type {};
}  // namespace __internal

/*
 * Replace every type argument of F<Args...> exactly as supplied.
 * The replacement count must match the positive FP++ arity of the source.
 * Vector and Array take one replacement. Array keeps its extent.
 */
template <typename FA, typename... Args>
    requires(applied::is_applied<FA>
             && (applied::applied_arity<FA> == sizeof...(Args)))
using rebind =
  __internal::__rebind<std::remove_cvref_t<FA>>::template type<Args...>;

/*
 * Compare outer constructors, ignoring type arguments and cv/ref qualifiers.
 * Each Array extent names a distinct constructor. String has no constructor.
 */
template <typename FA, typename FB>
inline constexpr bool is_same_f =
  __internal::__same_f<std::remove_cvref_t<FA>, std::remove_cvref_t<FB>>::value;

template <typename FA, typename FB>
concept IsSameF = is_same_f<FA, FB>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_REBIND_H
