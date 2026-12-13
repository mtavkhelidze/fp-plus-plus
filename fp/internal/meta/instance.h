/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_INSTANCE_H
#define __FP_INTERNAL_META_INSTANCE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // FP_PLUS_PLUS_INCLUDED_FROM_FP

#include <fp/data/types.h>

#include <cstddef>
#include <type_traits>

namespace fp::internal::meta::instance {

namespace __internal {
    template <typename>
    inline constexpr bool always_false = false;

    template <typename A>
    struct _type_class_instance {
        static constexpr std::size_t value = 0;
    };
    template <template <typename...> typename F, typename... A>
    struct _type_class_instance<F<A...>> {
        static constexpr std::size_t value = sizeof...(A);
    };

    template <typename A>
    struct _type_class_unary_instance : std::false_type {
        static_assert(
          always_false<A>,
          "F must be of the form F<A> (i.e.std::optional<int>)."
        );
    };
    template <template <typename> typename F, typename A>
    struct _type_class_unary_instance<F<A>> : std::true_type {};

    template <typename A>
    struct _type_class_binary_instance : std::false_type {
        static_assert(
          always_false<A>,
          "F must be of the form F<A, B> (i.e.std::pair<int, float>)."
        );
    };
    template <template <typename, typename> typename F, typename A, typename B>
    struct _type_class_binary_instance<F<A, B>> : std::true_type {};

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

template <typename F>
inline constexpr bool is_instance =
  __internal::_type_class_instance<std::decay_t<F>>::value > 0;

template <typename T>
inline constexpr bool is_tuple = __internal::_is_tuple<std::decay_t<T>>::value;

template <typename F>
inline constexpr bool is_unary_instance =
  __internal::_type_class_unary_instance<std::decay_t<F>>::value;

template <typename F>
inline constexpr bool is_binary_instance =
  __internal::_type_class_binary_instance<std::decay_t<F>>::value;

template <typename F>
inline constexpr std::size_t instance_arity =
  __internal::_type_class_instance<std::decay_t<F>>::value;

}  // namespace fp::internal::meta::instance

#endif  // __FP_INTERNAL_META_INSTANCE_H
