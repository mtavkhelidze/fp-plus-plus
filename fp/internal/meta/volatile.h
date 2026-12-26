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

#include <type_traits>

namespace fp::internal::meta {
// Follow raw pointers and the collections that Box converts element by element.
template <typename A>
inline constexpr bool is_non_volatile = []() -> bool {
    using T = std::remove_reference_t<A>;
    if constexpr (std::is_volatile_v<T>) {
        return false;
    } else if constexpr (std::is_pointer_v<T>) {
        return is_non_volatile<std::remove_pointer_t<T>>;
    } else if constexpr (std::is_array_v<T>) {
        return is_non_volatile<std::remove_extent_t<T>>;
    } else if constexpr (array::IsArrayLike<T>) {
        return is_non_volatile<typename T::value_type>;
    } else {
        return true;
    }
}();

template <typename A>
concept NonVolatile = is_non_volatile<A>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_VOLATILE_H
