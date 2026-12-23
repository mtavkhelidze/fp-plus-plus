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

#include <fp/data/types.h>
#include <fp/internal/meta/string.h>

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <ranges>
#include <span>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fp::internal::array {
namespace __internal {
    template <typename A>
    inline constexpr bool is_array = std::is_bounded_array_v<A>;

    template <typename A, std::size_t N>
    inline constexpr bool is_array<data::Array<A, N>> = true;
}  // namespace __internal

template <typename A>
concept fixed_array = __internal::is_array<std::remove_cvref_t<A>>;

template <typename A>
concept is_initializer_list = std::same_as<
  std::remove_cvref_t<A>,
  std::initializer_list<typename std::remove_cvref_t<A>::value_type>>;

template <typename A>
inline constexpr bool is_array_like = fixed_array<A> || is_initializer_list<A>;

template <typename A>
concept array_like = is_array_like<A>;

namespace __internal {
    // Deduce one type per dimension without constructing or expanding a row.
    template <typename A>
    consteval auto owned_array_type() {
        using T = std::remove_cvref_t<A>;
        if constexpr (string::is_c_str<T>) {
            return std::type_identity<data::String>{};
        } else if constexpr (fixed_array<T>) {
            using E =
              decltype(owned_array_type<std::ranges::range_value_t<T>>())::type;
            constexpr auto n = decltype(std::span(std::declval<T&>()))::extent;
            return std::type_identity<data::Array<E, n>>{};
        } else if constexpr (std::is_pointer_v<T>) {
            return std::type_identity<data::Ptr<std::remove_pointer_t<T>>>{};
        } else {
            return std::type_identity<T>{};
        }
    }
}  // namespace __internal

template <typename A>
using owned_array_t = decltype(__internal::owned_array_type<A>())::type;

/// Rebuild only rows whose element type or storage must change.
template <typename A>
constexpr decltype(auto) own(A&& value) {
    using T = owned_array_t<A>;
    if constexpr (std::same_as<T, std::remove_cvref_t<A>>) {
        return std::forward<A>(value);
    } else if constexpr (string::is_c_str<A> && fixed_array<A>) {
        return data::String(value, std::ranges::find(value, '\0'));
    } else if constexpr (string::is_c_str<A>) {
        const char* text = value;
        return data::String(text ? text : "");
    } else if constexpr (std::is_pointer_v<T>) {
        return static_cast<T>(value);
    } else {
        using Item = std::conditional_t<
          std::is_lvalue_reference_v<A>, std::ranges::range_reference_t<A>,
          std::ranges::range_rvalue_reference_t<A>>;
        return [&]<std::size_t... I>(std::index_sequence<I...>) {
            return T{array::own(std::forward<Item>(value[I]))...};
        }(std::make_index_sequence<std::tuple_size_v<T>>{});
    }
}
}  // namespace fp::internal::array

#endif  // __FP_INTERNAL_META_ARRAY_H
