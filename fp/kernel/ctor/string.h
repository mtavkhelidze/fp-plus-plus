/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_CTOR_STRING_H
#define __FP_KERNEL_CTOR_STRING_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/data/types.h>
#include <fp/internal/meta/array.h>
#include <fp/internal/meta/string.h>

#include <algorithm>

namespace fp::kernel::ctor {
// @sig: string :: IsCStr T => T -> String
template <typename T>
    requires internal::meta::string::IsCStr<T>
[[nodiscard]] constexpr auto string(const T& str) -> data::String {
    if constexpr (internal::meta::array::IsFixedArray<T>) {
        return {str, std::ranges::find(str, '\0')};
    } else {
        // Non-null pointers and arrays of unknown bound need a terminator.
        const char* p = str;
        return p ? p : "";
    }
}
}  // namespace fp::kernel::ctor

#endif  // __FP_KERNEL_CTOR_STRING_H
