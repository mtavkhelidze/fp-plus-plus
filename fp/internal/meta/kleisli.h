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

#include <type_traits>

namespace fp::internal::meta::kleisli {

// Fn :: A -> F<B>
template <template <typename> typename F, typename Fn, typename A>
inline constexpr bool is_kleisli_arrow = requires(
  std::type_identity<std::remove_cvref_t<arrow::arrow_result<Fn, A>>> result
) { []<typename B>(std::type_identity<F<B>>) -> auto {}(result); };

template <template <typename> typename F, typename Fn, typename A>
concept IsKleisliArrow = arrow::IsArrow<Fn, A> && is_kleisli_arrow<F, Fn, A>;

}  // namespace fp::internal::meta::kleisli

#endif  // __FP_INTERNAL_META_KLEISLI_H
