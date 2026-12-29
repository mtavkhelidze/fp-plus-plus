/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_PRODUCT_H
#define __FP_INTERNAL_META_PRODUCT_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <tuple>
#include <type_traits>
#include <utility>

namespace fp::internal::meta::product {
namespace __internal {
    template <typename T>
    inline constexpr bool __tuple = false;

    template <typename... Ts>
    inline constexpr bool __tuple<std::tuple<Ts...>> = true;

    template <typename T>
    inline constexpr bool __pair = false;

    template <typename A, typename B>
    inline constexpr bool __pair<std::pair<A, B>> = true;
}  // namespace __internal

template <typename T>
inline constexpr bool is_tuple = __internal::__tuple<std::remove_cvref_t<T>>;

template <typename T>
concept IsTuple = is_tuple<T>;

template <typename T>
inline constexpr bool is_pair = __internal::__pair<std::remove_cvref_t<T>>;

template <typename T>
concept IsPair = is_pair<T>;

template <typename T>
inline constexpr bool is_product = is_tuple<T> || is_pair<T>;

template <typename T>
concept IsProduct = IsTuple<T> || IsPair<T>;
}  // namespace fp::internal::meta::product

#endif  // __FP_INTERNAL_META_PRODUCT_H
