/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_ARRAYS_H
#define __FP_KERNEL_OPS_ARRAYS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/array.h>
#include <fp/internal/meta/packing.h>
#include <fp/internal/meta/string.h>
#include <fp/internal/pack.h>

#include <array>
#include <initializer_list>
#include <utility>

namespace fp::kernel::ops {
// @sig: toArray :: IsFixedArray T => T -> Array<A, N>
template <internal::meta::array::IsFixedArray T>
    requires internal::meta::CanPack<T>
[[nodiscard]] constexpr auto toArray(T&& xs) {
    if constexpr (internal::meta::string::is_c_str<T>) {
        // Explicit array construction keeps every character, including nulls.
        return std::to_array(std::forward<T>(xs));
    } else {
        return internal::pack::pack(std::forward<T>(xs));
    }
}

// @sig: toVector :: initializer_list<T> -> Vector<A>
template <typename T>
    requires internal::meta::CanPack<std::initializer_list<T>>
[[nodiscard]] constexpr auto toVector(std::initializer_list<T> xs) {
    return internal::pack::pack(xs);
}
}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_ARRAYS_H
