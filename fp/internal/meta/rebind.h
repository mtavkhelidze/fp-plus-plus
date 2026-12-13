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
#include <fp/internal/meta/inner_type.h>

#include <type_traits>

namespace fp::internal::meta::rebind {

namespace __internal {
    template <typename F>
    struct __rebind_instance {};

    template <template <typename> typename F, typename A>
    struct __rebind_instance<F<A>> {
        template <typename B>
        using type = F<std::decay_t<B>>;
    };

    template <template <typename, typename> typename F, typename A, typename B>
    struct __rebind_instance<F<A, B>> {
        template <typename C, typename D>
        using type = F<std::decay_t<C>, std::decay_t<D>>;
    };

    template <typename FA, typename FB>
    struct __is_same_f : std::false_type {};

    template <template <typename> typename F, typename A, typename B>
    struct __is_same_f<F<A>, F<B>> : std::true_type {};
}  // namespace __internal

/// Transform F<A> into F<B>
template <typename F, typename B>
    requires(applied::is_unary_applied<F>)
using rebind = __internal::__rebind_instance<std::decay_t<F>>::template type<B>;

/// Transform F<A, B> into F<C, D>
template <typename F, typename C, typename D>
    requires(applied::is_binary_applied<F>)
using rebind_binary =
  __internal::__rebind_instance<std::decay_t<F>>::template type<C, D>;

template <typename FA, typename FB>
concept is_same_f =
  __internal::__is_same_f<std::decay_t<FA>, std::decay_t<FB>>::value;
}  // namespace fp::internal::meta::rebind

#endif  // __FP_INTERNAL_META_REBIND_H
