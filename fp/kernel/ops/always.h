/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_ALWAYS_H
#define __FP_KERNEL_OPS_ALWAYS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <utility>

namespace fp::kernel::ops {
namespace __always {
    struct callable {
        template <typename A>
        constexpr auto operator()(A&& a) const noexcept {
            return [a = std::forward<A>(a)](auto&& /*b*/) noexcept -> auto {
                return a;
            };
        }
    };
}  // namespace __always

// @sig: always :: A -> B -> A
inline constexpr __always::callable always{};

}  // namespace fp::kernel::ops
#endif  // __FP_KERNEL_OPS_ALWAYS_H
