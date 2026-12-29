/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_CAST_H
#define __FP_INTERNAL_META_CAST_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/data/types.h>
#include <fp/internal/meta/acceptable.h>
#include <fp/internal/meta/array.h>
#include <fp/internal/meta/string.h>

#include <concepts>
#include <cstddef>
#include <type_traits>

namespace fp::internal::meta {
namespace __internal {
    // @cast Unit -> Unit
    // @cast T -> T
    // @cast T& -> T
    // @cast const T& -> T
    // @cast T&& -> T
    // @cast String -> String
    // @cast String&& -> String
    // @cast R(Args...) -> R (*)(Args...)
    // @cast const U& -> std::decay_t<U>
    // @cast Lambda& -> Lambda
    // @cast std::function<R(Args...)> -> std::function<R(Args...)>
    template <typename T>
    struct __cast {
        using type = std::decay_t<T>;
    };

    template <typename T>
    using __cast_t = __cast<std::remove_cvref_t<T>>::type;

    // @cast char * -> String
    // @cast const char * -> String
    // @cast char[N] -> String
    // @cast const char[N] -> String
    // @cast const char[] -> String
    // @cast std::string_view -> String
    template <typename T>
        requires string::IsCStr<T> || string::IsStrView<T>
    struct __cast<T> {
        using type = data::String;
    };

    // @cast T[N] -> Array<T, N>
    // @cast const T[N] -> Array<T, N>
    // @cast Array<char, N> -> Array<char, N>
    // @cast String[N] -> Array<String, N>
    // @cast char *[N] -> Array<String, N>
    // @cast const char *[N] -> Array<String, N>
    // @cast Array<const char *, N> -> Array<String, N>
    // @cast char[M][N] -> Array<String, M>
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
    // @cast T[M][N][K] -> Array<Matrix<T, N, K>, M>
    // @cast Array<Array<Array<T, K>, N>, M> -> Array<Matrix<T, N, K>, M>
    // @cast T[M][N][K][L] -> Array<Array<Matrix<T, K, L>, N>, M>
    template <typename T, std::size_t N>
        requires(!string::IsCStr<T[N]>)
    struct __cast<T[N]> {
        using type = data::Array<__cast_t<T>, N>;
    };

    template <typename T, std::size_t N>
    struct __cast<data::Array<T, N>> {
        using type = data::Array<__cast_t<T>, N>;
    };

    // @cast Vector<Array<T, N>> -> Vector<Array<T, N>>
    // @cast std::initializer_list<T> -> Vector<T>
    // @cast std::initializer_list<const char *> -> Vector<String>
    // @cast std::initializer_list<Array<T, N>> -> Vector<Array<T, N>>
    // @cast initializer_list<initializer_list<T>> -> Vector<Vector<T>>
    // @cast Vector<T> -> Vector<cast<T>>
    template <typename T>
        requires array::IsVector<T> || array::IsInitList<T>
    struct __cast<T> {
        using type = data::Vector<__cast_t<typename T::value_type>>;
    };

    // @cast Tuple<Ts...> -> Tuple<cast<Ts>...>
    template <typename... Ts>
    struct __cast<data::Tuple<Ts...>> {
        using type = data::Tuple<__cast_t<Ts>...>;
    };

    // @cast Pair<A, B> -> Pair<cast<A>, cast<B>>
    template <typename A, typename B>
    struct __cast<data::Pair<A, B>> {
        using type = data::Pair<__cast_t<A>, __cast_t<B>>;
    };

    // @cast cast<> -> Nothing
    // @cast void -> Nothing
    // @cast const void -> Nothing
    template <typename T>
    using __input = std::conditional_t<std::is_void_v<T>, data::Nothing, T>;
}  // namespace __internal

template <typename T = void>
    requires CanAccept<__internal::__input<T>>
using cast = __internal::__cast_t<__internal::__input<T>>;

// An explicit F<const A> may retain const. References must become values.
template <typename A>
inline constexpr bool is_fp_value = requires {
    requires CanAccept<A> && std::same_as<std::remove_cv_t<A>, cast<A>>;
};

template <typename A>
concept IsFPValue = CanAccept<A> && std::same_as<std::remove_cv_t<A>, cast<A>>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_CAST_H
