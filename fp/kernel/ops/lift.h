/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_OPS_LIFT_H
#define __FP_KERNEL_OPS_LIFT_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/pure.h>
#include <fp/kernel/traits/is_pointed.h>

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

namespace fp::kernel::ops {
// @sig: lift :: Pointed F => (A -> B) -> A -> F<cast<B>>
template <template <typename> typename F, typename Fn>
    requires traits::IsPointed<F> && std::convertible_to<Fn, std::decay_t<Fn>>
constexpr auto lift(Fn&& f) {
    return [f = std::forward<Fn>(f)]<typename A>(
             const A& a
           ) -> decltype(pure<F>(std::invoke(f, a))) {
        return pure<F>(std::invoke(f, a));
    };
}
}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_LIFT_H
