/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_FLIP_H
#define __FP_KERNEL_OPS_FLIP_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/meta.h>

#include <concepts>
#include <utility>

namespace fp::kernel::ops {
// flip :: (A -> B -> C) -> B -> A -> C
template <typename Fn>
constexpr auto flip(Fn&& f) {
    return [f = std::forward<Fn>(f)]<typename B>(B&& b) -> auto {
        return
          [f, b = std::forward<B>(b)]<typename A>(A&& a) -> decltype(auto) {
              return f(std::forward<A>(a))(b);
          };
    };
}
}  // namespace fp::kernel::ops
#endif  // __FP_KERNEL_OPS_FLIP_H
