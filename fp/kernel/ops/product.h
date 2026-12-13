/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_PRODUCT_H
#define __FP_KERNEL_OPS_PRODUCT_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/data/data.h>
#include <fp/kernel/ops/map2.h>

namespace fp::kernel::ops {

// @sig: product :: Applicative F => F<A> -> F<B> -> F<Tuple<A, B>>
constexpr auto product = kernel::ops::map2([]<typename A>(const A& a) -> auto {
    return [a]<typename B>(const B& b) -> data::Tuple<A, B> {
        return data::Tuple{a, b};
    };
});
}  // namespace fp::kernel::ops
#endif  // __FP_KERNEL_OPS_PRODUCT_H
