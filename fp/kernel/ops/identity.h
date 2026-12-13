/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_IDENTITY_H
#define __FP_KERNEL_OPS_IDENTITY_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <utility>

namespace fp::kernel::ops {

namespace __identity {
    struct callable {
        template <typename A>
        constexpr auto operator()(A&& a) const noexcept -> A {
            return std::forward<A>(a);
        }
    };
}  // namespace __identity

// @sig: identity :: A -> A
inline constexpr __identity::callable identity{};

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_IDENTITY_H
