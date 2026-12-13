/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_SYNTAX_COMPOSE_OP_H
#define __FP_SYNTAX_COMPOSE_OP_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/ops.h>

#include <utility>

namespace fp::syntax {
constexpr auto operator*(auto&& f, auto&& g) {
    return kernel::ops::compose(
      std::forward<decltype(f)>(f), std::forward<decltype(g)>(g)
    );
}
}  // namespace fp::syntax

#endif  // __FP_SYNTAX_COMPOSE_OP_H
