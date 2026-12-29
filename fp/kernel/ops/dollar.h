/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_DOLLAR_H
#define __FP_KERNEL_OPS_DOLLAR_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

namespace fp::kernel::ops {

// @sig: dollar :: (A -> B) -> A -> B
// Direct application forwards the argument in its original value category.
template <typename Fn, typename A>
    requires std::invocable<Fn, A>
          && (!std::same_as<std::invoke_result_t<Fn, A>, void>)
constexpr auto dollar(Fn&& f, A&& a) -> decltype(auto) {
    return std::invoke(std::forward<Fn>(f), std::forward<A>(a));
}

}  // namespace fp::kernel::ops
#endif  // __FP_KERNEL_OPS_DOLLAR_H
