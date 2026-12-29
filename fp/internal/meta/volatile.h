/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_VOLATILE_H
#define __FP_INTERNAL_META_VOLATILE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/array.h>
#include <fp/internal/meta/pointer.h>
#include <fp/internal/meta/product.h>

#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fp::internal::meta {
// Check each field before packing can discard qualifiers.
template <typename A>
inline constexpr bool is_non_volatile = []() -> bool {
    using T = std::remove_reference_t<A>;
    if constexpr (std::is_volatile_v<T>) {
        return false;
    } else if constexpr (pointer::is_data_ptr<T>) {
        return is_non_volatile<std::remove_pointer_t<T>>;
    } else if constexpr (std::is_array_v<T>) {
        return is_non_volatile<std::remove_extent_t<T>>;
    } else if constexpr (product::is_product<T>) {
        return []<std::size_t... I>(std::index_sequence<I...>) {
            return (is_non_volatile<std::tuple_element_t<I, T>> && ...);
        }(std::make_index_sequence<std::tuple_size_v<T>>{});
    } else if constexpr (array::is_array_like<T> || array::is_vector<T>) {
        return is_non_volatile<typename T::value_type>;
    } else {
        return true;
    }
}();

template <typename A>
concept NonVolatile = is_non_volatile<A>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_VOLATILE_H
