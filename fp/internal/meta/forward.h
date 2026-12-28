/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_FORWARD_H
#define __FP_INTERNAL_META_FORWARD_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/volatile.h>

#include <concepts>
#include <utility>

namespace fp::internal::meta::forward {
template <typename T, typename A>
inline constexpr bool can_forward_to =
  is_non_volatile<T> && is_non_volatile<A> && std::convertible_to<T&&, A>;

template <typename T, typename A>
concept CanForwardTo =
  NonVolatile<T> && NonVolatile<A> && std::convertible_to<T&&, A>;

// @sig: to :: CanForwardTo T A => T -> T
// Forward directly into storage so even an immovable A can be built in place.
template <typename A, CanForwardTo<A> T>
[[nodiscard]] constexpr auto to(T&& value) noexcept -> decltype(auto) {
    return std::forward<T>(value);
}
}  // namespace fp::internal::meta::forward

#endif  // __FP_INTERNAL_META_FORWARD_H
