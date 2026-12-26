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

#include <array>
#include <cstddef>
#include <memory>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

namespace fp::data {

template <typename A>
using Alloc = std::allocator<A>;

template <typename A, std::size_t N>
using Array = std::array<A, N>;

template <typename A, std::size_t Rows, std::size_t Cols>
using Matrix = Array<Array<A, Cols>, Rows>;

namespace __internal {
    struct Nothing final {
        Nothing() = delete;
    };
}  // namespace __internal
using __internal::Nothing;

using Null = std::nullptr_t;

template <typename A>
using Ptr = const A*;

template <typename A>
using Shared = std::shared_ptr<A>;

using String = std::basic_string<char, std::char_traits<char>, Alloc<char>>;

template <typename... Ts>
using Tuple = std::tuple<Ts...>;

template <typename A>
using Unique = std::unique_ptr<A>;

using Unit = std::monostate;

template <typename A>
using Vector = std::vector<A, Alloc<A>>;

}  // namespace fp::data

namespace fp::kernel::ops {

// @sig: unit :: () -> Unit
[[nodiscard]] constexpr auto unit() noexcept -> data::Unit { return {}; }

}  // namespace fp::kernel::ops

#endif  // __FP_DATA_TYPES_H
