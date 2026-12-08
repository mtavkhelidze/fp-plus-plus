/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_IDENTITY_H
#define __FP_KERNEL_OPS_IDENTITY_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  //  FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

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
