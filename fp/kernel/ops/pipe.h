/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_PIPE_H
#define __FP_KERNEL_OPS_PIPE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/dollar.h>

#include <type_traits>
#include <utility>

namespace fp::kernel::ops {
// @sig: pipe :: (A -> B) -> (B -> C) -> A -> C
template <typename F, typename G>
constexpr auto pipe(F&& lhs, G&& rhs) -> decltype(auto) {
    return [lhs = std::forward<F>(lhs), rhs = std::forward<G>(rhs)]<typename A>(
             A&& a
           ) constexpr -> decltype(auto)
               requires requires(
                 const std::decay_t<F>& f, const std::decay_t<G>& g
               ) { ops::dollar(g, ops::dollar(f, std::forward<A>(a))); }
    { return ops::dollar(rhs, ops::dollar(lhs, std::forward<A>(a))); };
}
// pipe :: (A -> B) -> (A -> B)
template <typename F>
constexpr auto pipe(F&& f) {
    return std::forward<F>(f);
}
// pipe :: (A -> B) -> (B -> C) -> ... -> (Y -> Z) -> A -> Z
template <typename F, typename G, typename... Rest>
constexpr auto pipe(F&& f, G&& g, Rest&&... rest) {
    return fp::kernel::ops::pipe(
      pipe(std::forward<F>(f), std::forward<G>(g)), std::forward<Rest>(rest)...
    );
}

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_PIPE_H
