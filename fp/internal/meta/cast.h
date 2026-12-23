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

#include <fp/internal/storage/box.h>

#include <type_traits>
#include <utility>

namespace fp::internal::meta {
template <typename A>
using cast = decltype([] {
    if constexpr (std::is_void_v<A>) {
        return storage::Box();
    } else {
        return decltype(storage::Box(std::declval<A>())){};
    }
}())::kind;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_CAST_H
