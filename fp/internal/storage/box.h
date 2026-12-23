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
#include <fp/internal/meta/array.h>
#include <fp/internal/meta/string.h>

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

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
    // @cast Vector<Array<int, N>> -> Vector<Array<int, N>>
    explicit Box(const T& value) : data(std::make_shared<const T>(value)) {}

    template <array::fixed_array A>
        requires(!string::is_c_str<A>)
             && std::same_as<T, array::owned_array_t<A>>
    explicit Box(A&& xs)
        : data(std::make_shared<const T>(array::own(std::forward<A>(xs)))) {}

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

// @cast int[N] -> Array<int, N>
// @cast const U[N] -> Array<U, N>
// @cast Array<char, N> -> Array<char, N>
// @cast String[N] -> Array<String, N>
// @cast char *[N] -> Array<String, N>
// @cast const char *[N] -> Array<String, N>
// @cast Array<const char *, N> -> Array<String, N>
// @cast char[M][N] -> Array<String, M>
// @cast Array<std::shared_ptr<T>, N> -> Array<std::shared_ptr<T>, N>
// @cast Array<std::unique_ptr<A>, N>&& -> Array<std::unique_ptr<A>, N>
// @cast Tuple<Ts...>[N] -> Array<Tuple<Ts...>, N>
// @cast Array<Tuple<Ts...>, N> -> Array<Tuple<Ts...>, N>

// @cast int[M][N] -> Matrix<int, M, N>
// @cast const double[M][N] -> Matrix<double, M, N>
// @cast Array<Array<int, N>, M> -> Matrix<int, M, N>
// @cast Array<Array<const int, N>, M> -> Matrix<int, M, N>
// @cast Array<Array<char, N>, M> -> Matrix<char, M, N>
// @cast Array<int, N>[M] -> Matrix<int, M, N>
// @cast Array<int[N], M> -> Matrix<int, M, N>
// @cast char *[M][N] -> Matrix<String, M, N>
// @cast const char *[M][N] -> Matrix<String, M, N>
// @cast char[M][N][K] -> Matrix<String, M, N>
// @cast std::unique_ptr<A>[M][N] -> Matrix<std::unique_ptr<A>, M, N>

// @cast int[M][N][K] -> Array<Matrix<int, N, K>, M>
// @cast Array<Array<Array<int, K>, N>, M> -> Array<Matrix<int, N, K>, M>
// @cast int[M][N][K][L] -> Array<Array<Matrix<int, K, L>, N>, M>
// @cast Unique[1][1][1][1] -> Array<Array<Matrix<Unique, 1, 1>, 1>, 1>
template <array::fixed_array A>
    requires(!string::is_c_str<A>)
Box(const A&) -> Box<array::owned_array_t<A>>;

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
