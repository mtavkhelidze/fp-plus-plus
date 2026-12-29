/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_STRING_H
#define __FP_INTERNAL_META_STRING_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <string_view>
#include <type_traits>

namespace fp::internal::meta::string {
// Recognise types that decay to char* or const char*.
template <typename A>
inline constexpr bool is_c_str = std::is_same_v<std::decay_t<A>, char*>
                              || std::is_same_v<std::decay_t<A>, const char*>;

template <typename A>
concept IsCStr = is_c_str<A>;

template <typename A>
inline constexpr bool is_str_view =
  std::is_same_v<std::remove_cvref_t<A>, std::string_view>;

template <typename A>
concept IsStrView = is_str_view<A>;
}  // namespace fp::internal::meta::string

#endif  // __FP_INTERNAL_META_STRING_H
