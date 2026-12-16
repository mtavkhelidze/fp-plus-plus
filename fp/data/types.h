/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_DATA_TYPES_H
#define __FP_DATA_TYPES_H
#include <optional>
#include <variant>
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <array>
#include <cstddef>
#include <string>
#include <tuple>
#include <vector>

namespace fp::data {

namespace __internal {
    struct Nothing final {
        Nothing() = delete;
    };
}  // namespace __internal
using __internal::Nothing;

using Null = std::nullopt_t;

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

}  // namespace fp::data

namespace fp::kernel::ops {

// @sig: unit :: () -> Unit
[[nodiscard]] constexpr auto unit() noexcept -> data::Unit { return {}; }

}  // namespace fp::kernel::ops

#endif  // __FP_DATA_TYPES_H
