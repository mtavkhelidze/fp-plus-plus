/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_EXTRACT_H
#define __FP_KERNEL_OPS_EXTRACT_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/traits/is_pure.h>

namespace fp::kernel::ops {

// @sig: extract :: HasExtract F<A> => F<A> -> A
constexpr auto extract = []<typename FA>(const FA& fa) -> decltype(auto)
    requires traits::HasExtract<FA>
{ return FA::extract(fa); };

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_EXTRACT_H
