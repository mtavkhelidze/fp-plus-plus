/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_PURE_H
#define __FP_KERNEL_OPS_PURE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/cast.h>
#include <fp/kernel/traits/is_pure.h>

#include <utility>

namespace fp::kernel::ops {

// Infer the payload while preserving the original argument for F<A>::pure.
// @sig: pure :: HasPure F<A> T, A = fp::cast<T> => T -> F<A>
template <template <typename> typename F, typename T>
    requires traits::HasPure<F<internal::meta::cast<T>>, T>
inline auto pure(T&& value) -> F<internal::meta::cast<T>> {
    return F<internal::meta::cast<T>>::pure(std::forward<T>(value));
}
}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_PURE_H
