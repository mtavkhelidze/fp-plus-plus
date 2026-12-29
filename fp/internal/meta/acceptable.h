/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_ACCEPTABLE_H
#define __FP_INTERNAL_META_ACCEPTABLE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/array.h>
#include <fp/internal/meta/pointer.h>
#include <fp/internal/meta/product.h>
#include <fp/internal/meta/string.h>
#include <fp/internal/meta/volatile.h>

#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fp::internal::meta {
namespace __internal {
    // Check the declared types even where no element is read, e.g. Array<T, 0>.
    template <typename T>
    inline constexpr bool __can_accept = [] {
        using A = std::remove_cvref_t<T>;
        if constexpr (string::is_c_str<T>) {
            return true;
        } else if constexpr (std::is_array_v<A>) {
            return std::is_bounded_array_v<A>
                && __can_accept<std::remove_extent_t<A>>;
        } else if constexpr (array::is_array_like<A> || array::is_vector<A>) {
            return __can_accept<typename A::value_type>;
        } else if constexpr (product::is_product<A>) {
            return []<std::size_t... I>(std::index_sequence<I...>) {
                return (__can_accept<std::tuple_element_t<I, A>> && ...);
            }(std::make_index_sequence<std::tuple_size_v<A>>{});
        } else {
            return !std::is_null_pointer_v<A>
                && !pointer::is_data_ptr<A>
                && !pointer::is_smart_ptr<A>
                && requires { sizeof(std::decay_t<T>); };
        }
    }();
}  // namespace __internal

template <typename T>
inline constexpr bool can_accept =
  is_non_volatile<T> && __internal::__can_accept<T>;

template <typename T>
concept CanAccept = NonVolatile<T> && __internal::__can_accept<T>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_ACCEPTABLE_H
