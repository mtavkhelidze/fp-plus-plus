/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_DISCARD_H
#define __FP_KERNEL_OPS_DISCARD_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/data/data.h>
#include <fp/kernel/ops/as.h>

namespace fp::kernel::ops {

// @sig: discard :: Functor F => F<A> -> F<Unit>
inline auto discard = as(data::whatever);

}  // namespace fp::kernel::ops
#endif  // __FP_KERNEL_OPS_DISCARD_H
