/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_CORE_APPLICATIVE_H
#define __FP_CORE_APPLICATIVE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/apply.h>
#include <fp/kernel/ops/pure.h>
#include <fp/kernel/traits/is_applicative.h>

#include <utility>

namespace fp::core {
template <template <typename> typename F>
    requires kernel::traits::IsApplicative<F>
struct Applicative : Apply<F> {
    // @sig: pure :: T -> F<cast<T>>
    template <typename T>
    static auto pure(T&& value)
      -> decltype(kernel::ops::pure<F>(std::forward<T>(value))) {
        return kernel::ops::pure<F>(std::forward<T>(value));
    }
};
}  // namespace fp::core

#endif  // __FP_CORE_APPLICATIVE_H
