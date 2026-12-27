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
#include <fp/internal/meta/volatile.h>
#include <fp/kernel/ctor/string.h>
#include <fp/kernel/ops/arrays.h>

#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <type_traits>
#include <utility>

namespace fp::internal::storage {
template <meta::NonVolatile T>
struct alignas(16) Box {
  private:
    std::shared_ptr<const T> data;

  public:
    using kind = T;

    [[nodiscard]] auto empty() const -> bool { return !data; }
    /// Unchecked access. Requires !empty().
    [[nodiscard]] auto get() const -> const T& { return *data; }

    explicit Box() = default;

    // Copy even from rvalues so both boxes keep the same storage.
    Box(const Box&) = default;
    auto operator=(const Box&) -> Box& = default;

    // @cast Unit -> Unit
    // @cast T -> T
    // @cast T& -> T
    // @cast const T& -> T
    // @cast decltype(nullptr) -> Null
    // @cast String -> String
    // @cast String&& -> String
    // @cast Vector<Array<T, N>> -> Vector<Array<T, N>>
    // @cast const U& -> std::decay_t<U>
    // @cast Lambda& -> Lambda
    // @cast std::function<R(Args...)> -> std::function<R(Args...)>
    // @cast Shared<A> -> Shared<A>
    // @cast Tuple<Ts...> -> Tuple<Ts...>
    // @cast T&& -> T
    // @cast Unique<A>&& -> Unique<A>
    // @cast Array<std::unique_ptr<T>, N>&& -> Array<std::unique_ptr<T>, N>
    // Deduce A even for Box<T> so a conversion cannot hide volatile input.
    template <meta::NonVolatile A = T>
        requires std::convertible_to<A&&, T>
              && (!(std::same_as<T, data::String> && meta::string::IsCStr<A>))
    explicit Box(A&& value)
        : data(std::make_shared<const T>(std::forward<A>(value))) {}

    template <meta::array::IsFixedArray A>
    explicit Box(A&& xs)
        requires meta::NonVolatile<A>
              && (!std::same_as<T, std::remove_cvref_t<A>>)
              && std::same_as<T, decltype(kernel::ops::toArray(xs))>
        : data(
            std::make_shared<const T>(kernel::ops::toArray(std::forward<A>(xs)))
          ) {}

    template <meta::NonVolatile A>
    explicit Box(std::initializer_list<A> xs)
        requires std::same_as<T, decltype(kernel::ops::toVector(xs))>
        : data(std::make_shared<const T>(kernel::ops::toVector(xs))) {}

    template <meta::string::IsCStr A>
        requires meta::NonVolatile<A> && std::same_as<T, data::String>
    explicit Box(const A& text) : Box(kernel::ctor::string(text)) {}

    // A braced character buffer needs an array parameter to deduce its bound.
    template <std::size_t N>
        requires std::same_as<T, data::String>
    explicit Box(const char (&buf)[N]) : Box(kernel::ctor::string(buf)) {}
};

// The void specialization in cast.h returns Nothing directly.
// @cast void -> Nothing
// @cast const void -> Nothing
// @cast cast<> -> Nothing
Box() -> Box<data::Nothing>;

template <meta::NonVolatile A>
Box(const A&) -> Box<A>;

// @cast R(Args...) -> R (*)(Args...)
template <meta::NonVolatile Fn>
    requires std::is_function_v<Fn>
Box(const Fn&) -> Box<Fn*>;

// The pointer guide preserves the bound of the array it points to.
// @cast T * -> Ptr<T>
// @cast const T * -> Ptr<T>
// @cast T * const&& -> Ptr<T>
// @cast void * -> Ptr<void>
// @cast T ** -> Ptr<T *>
// @cast T *(*)[N] -> Ptr<T *[N]>
template <meta::NonVolatile T>
    requires(!meta::string::IsCStr<T*>)
Box(T* const&) -> Box<data::Ptr<T>>;

// --- Arrays and initializer lists ---

// @cast T[N] -> Array<T, N>
// @cast const T[N] -> Array<T, N>
// @cast Array<char, N> -> Array<char, N>
// @cast String[N] -> Array<String, N>
// @cast char *[N] -> Array<String, N>
// @cast const char *[N] -> Array<String, N>
// @cast Array<const char *, N> -> Array<String, N>
// @cast char[M][N] -> Array<String, M>
// @cast Array<std::shared_ptr<T>, N> -> Array<std::shared_ptr<T>, N>
// @cast Tuple<Ts...>[N] -> Array<Tuple<Ts...>, N>
// @cast Array<Tuple<Ts...>, N> -> Array<Tuple<Ts...>, N>
// @cast T[M][N] -> Matrix<T, M, N>
// @cast const T[M][N] -> Matrix<T, M, N>
// @cast Array<Array<T, N>, M> -> Matrix<T, M, N>
// @cast Array<Array<const T, N>, M> -> Matrix<T, M, N>
// @cast Array<Array<char, N>, M> -> Matrix<char, M, N>
// @cast Array<T, N>[M] -> Matrix<T, M, N>
// @cast Array<T[N], M> -> Matrix<T, M, N>
// @cast char *[M][N] -> Matrix<String, M, N>
// @cast const char *[M][N] -> Matrix<String, M, N>
// @cast char[M][N][K] -> Matrix<String, M, N>
// @cast std::unique_ptr<T>[M][N] -> Matrix<std::unique_ptr<T>, M, N>
// @cast T[M][N][K] -> Array<Matrix<T, N, K>, M>
// @cast Array<Array<Array<T, K>, N>, M> -> Array<Matrix<T, N, K>, M>
// @cast T[M][N][K][L] -> Array<Array<Matrix<T, K, L>, N>, M>
// @cast Unique[M][N][K][L] -> Array<Array<Matrix<Unique, K, L>, N>, M>
template <meta::array::IsFixedArray A>
    requires meta::NonVolatile<A> && (!meta::string::IsCStr<A>)
Box(const A& xs) -> Box<decltype(kernel::ops::toArray(xs))>;

// @cast std::initializer_list<T> -> Vector<T>
// @cast std::initializer_list<const char *> -> Vector<String>
// @cast std::initializer_list<Tuple<Ts...>> -> Vector<Tuple<Ts...>>
// @cast std::initializer_list<Array<T, N>> -> Vector<Array<T, N>>
// @cast std::initializer_list<std::initializer_list<T>> -> Vector<Vector<T>>
template <meta::array::IsInitList A>
    requires meta::NonVolatile<A>
Box(const A& xs) -> Box<decltype(kernel::ops::toVector(xs))>;

// --- Strings ---

// @cast char * -> String
// @cast const char * -> String
// @cast char[N] -> String
// @cast const char[N] -> String
// @cast const char[] -> String
template <meta::string::IsCStr A>
    requires meta::NonVolatile<A>
Box(const A&) -> Box<data::String>;
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_BOX_H
