/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_KLEISLI_H
#define __FP_INTERNAL_META_KLEISLI_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/arrow.h>
#include <fp/internal/meta/rebind.h>

namespace fp::internal::meta::kleisli {

template <template <typename> typename F, typename Fn, typename A>
inline constexpr bool is_kleisli_arrow = requires {
    requires arrow::IsArrow<Fn, A> && IsSameF<arrow::arrow_result<Fn, A>, F<A>>;
};

template <template <typename> typename F, typename Fn, typename A>
concept IsKleisliArrow = is_kleisli_arrow<F, Fn, A>;

}  // namespace fp::internal::meta::kleisli

#endif  // __FP_INTERNAL_META_KLEISLI_H
