/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_PACKING_H
#define __FP_INTERNAL_META_PACKING_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/data/types.h>
#include <fp/internal/meta/acceptable.h>
#include <fp/internal/meta/array.h>
#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/product.h>
#include <fp/internal/meta/string.h>

#include <concepts>
#include <cstddef>
#include <ranges>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fp::internal::meta {
template <typename T>
inline constexpr bool needs_packing = requires {
    requires CanAccept<T> && (!std::same_as<std::decay_t<T>, cast<T>>);
};

template <typename T>
concept NeedsPacking =
  CanAccept<T> && (!std::same_as<std::decay_t<T>, cast<T>>);

namespace __internal {
    template <typename T>
    using __element = std::conditional_t<
      std::is_lvalue_reference_v<T>,
      std::ranges::range_reference_t<T>,
      std::ranges::range_rvalue_reference_t<T>>;

    template <typename T, typename A, std::size_t... I>
    consteval auto __can_pack_product(std::index_sequence<I...> /*indices*/)
      -> bool;

    // T retains the source category. A is the result supplied by cast.
    template <typename T, typename A>
    inline constexpr bool __can_pack = []() -> auto {
        using X = std::remove_cvref_t<T>;
        constexpr bool convertible =
          requires { requires std::convertible_to<T&&, A>; };
        constexpr bool unchanged = std::is_same_v<X, A>;
        constexpr bool moves_buffer =
          array::is_vector<T> && std::is_same_v<T&&, A&&>;

        if constexpr (unchanged && !convertible) {
            // An unchanged collection must support construction as a whole.
            return false;
        } else if constexpr (string::is_c_str<T> || moves_buffer) {
            return true;
        } else if constexpr (
          array::is_init_list<T> || (array::is_vector<T> && unchanged)
        ) {
            // Lists and vector copies read const elements. A vector declares
            // a copy constructor even when its elements cannot be copied.
            return __can_pack<
              const typename X::value_type&, typename A::value_type>;
        } else if constexpr (array::is_fixed_array<T> || array::is_vector<T>) {
            using B = A::value_type;
            if constexpr (std::is_same_v<A, data::Array<B, 0>>) {
                return true;
            } else {
                return __can_pack<__element<T>, B>;
            }
        } else if constexpr (product::is_product<T>) {
            return __can_pack_product<T, A>(
              std::make_index_sequence<std::tuple_size_v<X>>{}
            );
        } else {
            return convertible;
        }
    }();

    // @sig: __can_pack_product :: IndexSequence -> Bool
    template <typename T, typename A, std::size_t... I>
    consteval auto __can_pack_product(std::index_sequence<I...> /*indices*/)
      -> bool {
        return (
          __can_pack<
            decltype(std::get<I>(std::declval<T>())),
            std::tuple_element_t<I, A>>
          && ...
        );
    }
}  // namespace __internal

template <typename T>
inline constexpr bool can_pack =
  requires { requires CanAccept<T> && __internal::__can_pack<T, cast<T>>; };

template <typename T>
concept CanPack = CanAccept<T> && __internal::__can_pack<T, cast<T>>;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_PACKING_H
