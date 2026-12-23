/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_DATA_TYPES_H
#define __FP_DATA_TYPES_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/array.h>
#include <fp/internal/meta/string.h>
#include <fp/internal/meta/volitile.h>

#include <array>
#include <cstddef>
#include <ranges>
#include <string>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>

namespace fp::data {

namespace __internal {
    struct Nothing final {
        Nothing() = delete;
    };
}  // namespace __internal
using __internal::Nothing;

using Null = std::nullptr_t;

template <typename A>
using Ptr = const A*;

using Unit = std::monostate;

template <typename... Ts>
using Tuple = std::tuple<Ts...>;

using String = std::string;

template <typename A>
using Vector = std::vector<A>;

template <typename A>
using Matrix = Vector<Vector<A>>;

template <typename A, std::size_t N>
using Array = std::array<A, N>;

namespace __internal {
    template <typename A>
    using cell = std::conditional_t<
      internal::string::is_c_str<A>,
      String,
      std::conditional_t<
        std::is_pointer_v<A>,
        Ptr<std::remove_pointer_t<A>>,
        internal::array::owned_array_t<A>>>;

    template <typename E>
    auto collection() -> Vector<cell<E>>;

    template <internal::array::array_like E>
        requires(!internal::string::is_c_str<E>)
    auto collection() -> Matrix<cell<std::ranges::range_value_t<E>>>;
}  // namespace __internal

/// A collection of rows is a Matrix. C strings count as individual values.
template <internal::meta::non_volatile E>
using Collection = decltype(__internal::collection<std::remove_cvref_t<E>>());

}  // namespace fp::data

namespace fp::kernel::ops {

// @sig: unit :: () -> Unit
[[nodiscard]] constexpr auto unit() noexcept -> data::Unit { return {}; }

}  // namespace fp::kernel::ops

#endif  // __FP_DATA_TYPES_H
