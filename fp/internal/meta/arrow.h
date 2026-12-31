/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_INTERNAL_META_ARROW_H
#define __FP_INTERNAL_META_ARROW_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <concepts>
#include <type_traits>

namespace fp::internal::meta::arrow {

// Fn :: A -> B
// Call the function as a const lvalue with a const reference to A.
template <typename Fn, typename A>
inline constexpr bool is_arrow = requires {
    requires std::invocable<const std::decay_t<Fn>&, const A&>;
    requires !std::same_as<
      std::invoke_result_t<const std::decay_t<Fn>&, const A&>, void>;
};

template <typename Fn, typename A>
concept IsArrow = is_arrow<Fn, A>;

// Preserve the exact result, including references.
template <typename Fn, typename A>
    requires IsArrow<Fn, A>
using arrow_result = std::invoke_result_t<const std::decay_t<Fn>&, const A&>;

// Fn :: A -> B -> C
template <typename Fn, typename A, typename B>
inline constexpr bool is_sparrow =
  requires { requires IsArrow<Fn, A> && IsArrow<arrow_result<Fn, A>, B>; };

template <typename Fn, typename A, typename B>
concept IsSparrow = is_sparrow<Fn, A, B>;

}  // namespace fp::internal::meta::arrow

#endif  // __FP_INTERNAL_META_ARROW_H
