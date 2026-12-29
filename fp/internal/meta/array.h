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
#include <cstddef>
#include <initializer_list>
#include <type_traits>
#include <vector>

namespace fp::internal::meta::array {
namespace __internal {
    template <typename A>
    inline constexpr bool __fixed = std::is_bounded_array_v<A>;

    template <typename A, std::size_t N>
    inline constexpr bool __fixed<std::array<A, N>> = true;

    template <typename A>
    inline constexpr bool __init = false;

    template <typename A>
    inline constexpr bool __init<std::initializer_list<A>> = true;

    template <typename A>
    inline constexpr bool __vector = false;

    template <typename A, typename Alloc>
    inline constexpr bool __vector<std::vector<A, Alloc>> = true;
}  // namespace __internal

template <typename A>
inline constexpr bool is_fixed_array =
  __internal::__fixed<std::remove_cvref_t<A>>;

template <typename A>
concept IsFixedArray = is_fixed_array<A>;

template <typename A>
inline constexpr bool is_init_list = __internal::__init<std::remove_cvref_t<A>>;

template <typename A>
concept IsInitList = is_init_list<A>;

template <typename A>
inline constexpr bool is_array_like = is_fixed_array<A> || is_init_list<A>;

template <typename A>
concept IsArrayLike = IsFixedArray<A> || IsInitList<A>;

template <typename A>
inline constexpr bool is_vector = __internal::__vector<std::remove_cvref_t<A>>;

template <typename A>
concept IsVector = is_vector<A>;
}  // namespace fp::internal::meta::array

#endif  // __FP_INTERNAL_META_ARRAY_H
