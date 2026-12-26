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
#include <fp/internal/storage/box.h>

#include <type_traits>
#include <utility>

namespace fp::internal::meta {
namespace __internal {
    template <typename A>
    struct __cast {
        using type = decltype(storage::Box(std::declval<A>()))::kind;
    };

    template <typename A>
        requires std::is_void_v<A>
    struct __cast<A> {
        using type = data::Nothing;
    };
}  // namespace __internal

template <typename A = void>
using cast = __internal::__cast<A>::type;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_CAST_H
