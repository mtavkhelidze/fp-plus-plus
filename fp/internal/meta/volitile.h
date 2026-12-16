/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_VOLITILE_H
#define __FP_INTERNAL_META_VOLITILE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <cstddef>
#include <type_traits>

namespace fp::internal::meta {
namespace __internal {
    template <typename A>
    inline constexpr bool has_volatile_element = false;
}  // namespace __internal

/// Inspect the original qualifiers before looking through arrays and wrappers.
template <typename A>
inline constexpr bool is_volatile =
  std::is_volatile_v<std::remove_reference_t<A>>
  || __internal::has_volatile_element<
    std::remove_all_extents_t<std::remove_cvref_t<A>>>;

namespace __internal {
    template <typename A>
    inline constexpr bool has_volatile_element<A*> = is_volatile<A>;

    template <typename A, typename C>
    inline constexpr bool has_volatile_element<A C::*> = is_volatile<A>;

    template <template <typename...> typename F, typename... As>
    inline constexpr bool has_volatile_element<F<As...>> =
      (is_volatile<As> || ...);

    template <
      template <typename, std::size_t> typename F,
      typename A,
      std::size_t N>
    inline constexpr bool has_volatile_element<F<A, N>> = is_volatile<A>;

    template <typename A>
    consteval auto reject_volatile() -> bool {
        static_assert(
          !is_volatile<A>, "cannot use volatile values, snapshot them first"
        );
        return false;
    }
}  // namespace __internal

/// Report a rejected input once for both the value and its references.
template <typename A>
concept non_volatile = !is_volatile<A>
                    || __internal::reject_volatile<
                      std::remove_const_t<std::remove_reference_t<A>>>();
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_VOLITILE_H
