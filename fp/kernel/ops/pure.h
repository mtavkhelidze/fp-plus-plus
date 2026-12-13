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

#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_pure.h>

namespace fp::kernel::ops {

/**
 * Lift a value into the context of a type constructor `F`.
 *
 * `pure<F>(x)` wraps the raw C++ value `x` (type `T`) into the
 * FP-normalized (fp::cast-ed) type `A` and then calls `F<A>::pure(x)`.
 *
 * Here:
 *   - `T` is the original C++ type of the value.
 *   - `A` is the FP-normalized type used inside the type constructor `F`.
 *
 * Example:
 *   auto idValue = pure<Id>(42); // Id<int> containing 42
 */
// @sig: pure :: WithPure F, A = fp::cast<T> => T -> F<A>
template <template <typename> typename F, typename T>
    requires traits::HasPure<F<internal::meta::cast::cast<T>>>
inline auto pure(T&& value) -> F<internal::meta::cast::cast<T>> {
    return F<internal::meta::cast::cast<T>>::pure(std::forward<T>(value));
}
}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_PURE_H
