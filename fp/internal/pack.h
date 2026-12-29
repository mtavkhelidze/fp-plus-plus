/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_PACK_H
#define __FP_INTERNAL_PACK_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/array.h>
#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/packing.h>
#include <fp/internal/meta/product.h>
#include <fp/internal/meta/string.h>

#include <algorithm>
#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fp::internal::pack {
// Define after all pack overloads so each can handle nested inputs.
template <meta::CanPack T>
[[nodiscard]] constexpr auto forward(T&& x) -> decltype(auto);

// @sig: pack :: CanPack T => T -> cast<T>
template <meta::CanPack T>
    requires(!meta::NeedsPacking<T>)
[[nodiscard]] constexpr auto pack(T&& x) -> meta::cast<T> {
    return std::forward<T>(x);
}

template <meta::CanPack T>
    requires meta::string::IsCStr<T>
[[nodiscard]] constexpr auto pack(T&& text) -> meta::cast<T> {
    if constexpr (std::is_bounded_array_v<std::remove_reference_t<T>>) {
        return {text, std::ranges::find(text, '\0')};
    } else {
        const char* p = text;
        return p ? p : "";
    }
}

template <meta::CanPack T>
    requires meta::string::IsStrView<T>
[[nodiscard]] constexpr auto pack(T&& text) -> meta::cast<T> {
    return meta::cast<T>{text};
}

template <meta::CanPack T>
    requires meta::NeedsPacking<T>
          && meta::array::IsFixedArray<T>
          && (!meta::string::IsCStr<T>)
[[nodiscard]] constexpr auto pack(T&& xs) -> meta::cast<T> {
    using A = meta::cast<T>;
    return [&]<std::size_t... I>(std::index_sequence<I...>) -> A {
        if constexpr (std::is_lvalue_reference_v<T>) {
            return A{pack::forward(xs[I])...};
        } else {
            return A{pack::forward(std::move(xs[I]))...};
        }
    }(std::make_index_sequence<std::tuple_size_v<A>>{});
}

template <meta::CanPack T>
    requires meta::array::IsInitList<T>
[[nodiscard]] constexpr auto pack(T&& xs) -> meta::cast<T> {
    meta::cast<T> values;
    values.reserve(xs.size());
#pragma unroll 512
    for (const auto& x : xs) {
        values.emplace_back(pack::forward(x));
    }
    return values;
}

template <meta::CanPack T>
    requires meta::NeedsPacking<T> && meta::array::IsVector<T>
[[nodiscard]] constexpr auto pack(T&& xs) -> meta::cast<T> {
    meta::cast<T> values;
    values.reserve(xs.size());
#pragma unroll 512
    for (auto&& x : xs) {
        if constexpr (std::is_lvalue_reference_v<T>) {
            values.emplace_back(pack::forward(x));
        } else {
            values.emplace_back(pack::forward(std::move(x)));
        }
    }
    return values;
}

template <meta::CanPack T>
    requires meta::NeedsPacking<T> && meta::product::IsTuple<T>
[[nodiscard]] constexpr auto pack(T&& xs) -> meta::cast<T> {
    return std::apply(
      [](auto&&... fields) -> meta::cast<T> {
          return {pack::forward(std::forward<decltype(fields)>(fields))...};
      },
      std::forward<T>(xs)
    );
}

template <meta::CanPack T>
    requires meta::NeedsPacking<T> && meta::product::IsPair<T>
[[nodiscard]] constexpr auto pack(T&& xs) -> meta::cast<T> {
    return {
      pack::forward(std::get<0>(std::forward<T>(xs))),
      pack::forward(std::get<1>(std::forward<T>(xs))),
    };
}

// @sig: forward :: CanPack T => T -> T | cast<T>
template <meta::CanPack T>
[[nodiscard]] constexpr auto forward(T&& x) -> decltype(auto) {
    if constexpr (meta::needs_packing<T>) {
        return pack::pack(std::forward<T>(x));
    } else {
        return std::forward<T>(x);
    }
}
}  // namespace fp::internal::pack

#endif  // __FP_INTERNAL_PACK_H
