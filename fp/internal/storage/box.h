/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_STORAGE_BOX_H
#define __FP_INTERNAL_STORAGE_BOX_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/data/types.h>
#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/array.h>
#include <fp/internal/meta/string.h>
#include <fp/internal/meta/volitile.h>

#include <memory>

namespace fp::internal::storage {
template <typename T>
struct alignas(16) Box {
  private:
    std::shared_ptr<const T> data;

  public:
    using kind = T;

    [[nodiscard]] auto empty() const -> bool { return !data; }
    /// Unchecked access. Requires !empty().
    [[nodiscard]] auto get() const -> const T& { return *data; }

    explicit Box() = default;

    // @cast Unit -> Unit
    // @cast T -> T
    // @cast T& -> T
    // @cast const T& -> T
    // @cast T&& -> T
    // @cast decltype(nullptr) -> Null
    explicit Box(const T& value) : data(std::make_shared<const T>(value)) {}
};

// @cast void -> Nothing
// @cast const void -> Nothing
Box() -> Box<data::Nothing>;
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_BOX_H
