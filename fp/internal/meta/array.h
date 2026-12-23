/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_ARRAY_H
#define __FP_INTERNAL_META_ARRAY_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <array>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <type_traits>

namespace fp::internal::array {
namespace __internal {
    template <typename A>
    inline constexpr bool is_array = std::is_bounded_array_v<A>;

    template <typename A, std::size_t N>
    inline constexpr bool is_array<std::array<A, N>> = true;

    template <typename A>
    consteval auto owned_array_type() {
        if constexpr (std::is_array_v<A>) {
            using E =
              decltype(owned_array_type<std::remove_extent_t<A>>())::type;
            return std::type_identity<std::array<E, std::extent_v<A>>>{};
        } else {
            return std::type_identity<A>{};
        }
    }
}  // namespace __internal

template <typename A>
concept is_initializer_list = std::same_as<
  std::remove_cvref_t<A>,
  std::initializer_list<typename std::remove_cvref_t<A>::value_type>>;

template <typename A>
inline constexpr bool is_array_like =
  __internal::is_array<std::remove_cvref_t<A>> || is_initializer_list<A>;

template <typename A>
concept array_like = is_array_like<A>;

/// Preserve every remaining native array extent in an owning std::array.
template <typename A>
using owned_array_t =
  decltype(__internal::owned_array_type<std::remove_reference_t<A>>())::type;
}  // namespace fp::internal::array

#endif  // __FP_INTERNAL_META_ARRAY_H
