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

namespace fp::internal::meta {
template <typename A>
using cast = decltype(storage::deduce_box<A>())::kind;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_CAST_H
