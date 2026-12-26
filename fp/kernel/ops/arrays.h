/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_ARRAYS_H
#define __FP_KERNEL_OPS_ARRAYS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/data/types.h>
#include <fp/internal/meta/array.h>
#include <fp/internal/meta/string.h>

#include <algorithm>
#include <array>
#include <concepts>
#include <initializer_list>
#include <ranges>
#include <span>
#include <type_traits>
#include <utility>

namespace fp::kernel::ops {
namespace __internal {
    template <typename A>
    constexpr auto element(A&& x) -> decltype(auto);

    template <typename A>
    using element_type =
      std::remove_cvref_t<decltype(__internal::element(std::declval<A>()))>;
}  // namespace __internal

// @sig: toArray :: IsFixedArray A => A -> Array<E, N>
template <typename A>
    requires internal::meta::array::IsFixedArray<A>
[[nodiscard]] constexpr auto toArray(A&& xs) -> data::Array<
  __internal::element_type<std::ranges::range_value_t<A>>,
  decltype(std::span(xs))::extent> {
    using E = __internal::element_type<std::ranges::range_value_t<A>>;
    constexpr auto n = decltype(std::span(xs))::extent;
    if constexpr (std::same_as<std::remove_cvref_t<A>, data::Array<E, n>>) {
        return std::forward<A>(xs);
    } else if constexpr (
      std::is_bounded_array_v<std::remove_cvref_t<A>>
      && std::same_as<E, std::ranges::range_value_t<A>>
    ) {
        return std::to_array(std::forward<A>(xs));
    } else {
        using Ref = std::conditional_t<
          std::is_lvalue_reference_v<A>, std::ranges::range_reference_t<A>,
          std::ranges::range_rvalue_reference_t<A>>;
        return [&]<std::size_t... I>(std::index_sequence<I...>) {
            return data::Array<E, n>{
              __internal::element(std::forward<Ref>(xs[I]))...
            };
        }(std::make_index_sequence<n>{});
    }
}

// @sig: toVector :: initializer_list<A> -> Vector<E>
template <typename A>
[[nodiscard]] constexpr auto toVector(std::initializer_list<A> xs)
  -> data::Vector<__internal::element_type<A>> {
    using E = __internal::element_type<A>;
    if constexpr (std::same_as<A, E>) {
        return data::Vector<E>(xs);
    } else {
        data::Vector<E> result;
        result.reserve(xs.size());
        for (const auto& x : xs) {
            result.emplace_back(__internal::element(x));
        }
        return result;
    }
}

namespace __internal {
    template <typename A>
    constexpr auto element(A&& x) -> decltype(auto) {
        if constexpr (internal::meta::string::IsCStr<A>) {
            if constexpr (internal::meta::array::IsFixedArray<A>) {
                return data::String(x, std::ranges::find(x, '\0'));
            } else {
                return data::String(x ? x : "");
            }
        } else if constexpr (std::is_pointer_v<std::remove_reference_t<A>>) {
            using T = std::remove_pointer_t<std::remove_reference_t<A>>;
            return static_cast<data::Ptr<T>>(x);
        } else if constexpr (internal::meta::array::IsFixedArray<A>) {
            return ops::toArray(std::forward<A>(x));
        } else if constexpr (internal::meta::array::IsInitList<A>) {
            return ops::toVector(x);
        } else {
            return std::forward<A>(x);
        }
    }
}  // namespace __internal
}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_ARRAYS_H
