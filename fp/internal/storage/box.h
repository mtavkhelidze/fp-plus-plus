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
#include <fp/internal/meta/string.h>

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>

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
    // @cast String -> String
    // @cast String&& -> String
    explicit Box(const T& value) : data(std::make_shared<const T>(value)) {}

    template <string::is_c_str A>
        requires std::same_as<T, data::String> && std::is_pointer_v<A>
    explicit Box(const A& text)
        : data(std::make_shared<const T>(text ? text : "")) {}

    template <std::size_t N>
        requires std::same_as<T, data::String>
    explicit Box(const char (&buf)[N])
        : data(std::make_shared<const T>(buf, std::ranges::find(buf, '\0'))) {}

    template <std::same_as<char[]> A>
        requires std::same_as<T, data::String>
    explicit Box(const A& text) : data(std::make_shared<const T>(text)) {}
};

// @cast void -> Nothing
// @cast const void -> Nothing
Box() -> Box<data::Nothing>;

// @cast T * -> Ptr<T>
// @cast const T * -> Ptr<T>
// @cast T * const&& -> Ptr<T>
// @cast void * -> Ptr<void>
// @cast T ** -> Ptr<T *>
template <typename T>
    requires(!string::is_c_str<T*>)
Box(T* const&) -> Box<data::Ptr<T>>;

// --- Vector / Array ---

// The pointer guide preserves the bound of the array it points to.
// @cast T *(*)[N] -> Ptr<T *[N]>

// --- Strings ---

// @cast char * -> String
// @cast const char * -> String
// @cast char[N] -> String
// @cast const char[N] -> String
// @cast const char[] -> String
template <string::is_c_str A>
Box(const A&) -> Box<data::String>;
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_BOX_H
