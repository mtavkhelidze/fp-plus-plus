/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_POINTER_H
#define __FP_INTERNAL_META_POINTER_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <memory>
#include <type_traits>

namespace fp::internal::meta::pointer {
namespace __internal {
    template <typename T>
    inline constexpr bool __data = false;

    template <typename T>
    inline constexpr bool __data<T*> = !std::is_function_v<T>;

    template <typename T>
    inline constexpr bool __smart = false;

    template <typename T, typename D>
    inline constexpr bool __smart<std::unique_ptr<T, D>> = true;

    template <typename T>
    inline constexpr bool __smart<std::shared_ptr<T>> = true;

    template <typename T>
    inline constexpr bool __smart<std::weak_ptr<T>> = true;
}  // namespace __internal

// Keep array bounds intact. Only actual pointers qualify.
template <typename T>
inline constexpr bool is_data_ptr = __internal::__data<std::remove_cvref_t<T>>;

template <typename T>
concept IsDataPtr = is_data_ptr<T>;

template <typename T>
inline constexpr bool is_smart_ptr =
  __internal::__smart<std::remove_cvref_t<T>>;

template <typename T>
concept IsSmartPtr = is_smart_ptr<T>;
}  // namespace fp::internal::meta::pointer

#endif  // __FP_INTERNAL_META_POINTER_H
