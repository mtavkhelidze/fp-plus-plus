/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_LIFT_H
#define __FP_KERNEL_OPS_LIFT_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/pure.h>

#include <utility>

namespace fp::kernel::ops {
/**
 * Lifts a function `f` into the context of`F`.
 *
 * Given a function `fn: A -> B`, `lift<F>(fn)` returns a function
 * `A -> F<B>` by composing `fn` with `pure<F>`.
 *
 * Example:
 *   aut    o lifted = lift<Id>([](int x) { return x + 1; });
 *   auto result = lifted(5); // result is Id<int> containing
 * Lift
 */
// @sig: lift :: WithPure F => (A -> B) -> A -> F<B>
template <template <typename> typename F, typename Fn>
inline auto lift(Fn&& ff) {
    return [ff = std::forward<Fn>(ff)]<typename A>(A&& a) -> decltype(auto) {
        return pure<F>(ff(std::forward<A>(a)));
    };
}
}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_LIFT_H
