/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_EXTRACT_H
#define __FP_KERNEL_OPS_EXTRACT_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  //  FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

#include <fp/kernel/traits/is_pure.h>

namespace fp::kernel::ops {

// @sig: extract :: WithPure F => F<A> -> A
constexpr auto extract = []<typename FA>(const FA& fa) -> decltype(auto)
    requires traits::HasExtract<FA>
{ return FA::extract(fa); };

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_EXTRACT_H
