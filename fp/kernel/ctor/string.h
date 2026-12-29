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
#include <fp/internal/meta/string.h>
#include <fp/internal/meta/volatile.h>
#include <fp/internal/pack.h>

namespace fp::kernel::ctor {
// @sig: string :: IsCStr T => T -> String
template <internal::meta::NonVolatile T>
    requires internal::meta::string::IsCStr<T>
[[nodiscard]] constexpr auto string(const T& str) -> data::String {
    return internal::pack::pack(str);
}
}  // namespace fp::kernel::ctor

#endif  // __FP_KERNEL_CTOR_STRING_H
