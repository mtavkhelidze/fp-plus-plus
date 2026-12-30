/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_APPLICATIVE_H
#define __FP_KERNEL_TRAITS_IS_APPLICATIVE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/traits/is_apply.h>
#include <fp/kernel/traits/is_pure.h>

namespace fp::kernel::traits {
template <template <typename...> typename F>
inline constexpr bool is_applicative = is_apply<F> && is_with_pure<F>;

template <template <typename...> typename F>
concept IsApplicative = IsApply<F> && IsWithPure<F>;
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_APPLICATIVE_H
