/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_STORAGE_BACKEND_H
#define __FP_INTERNAL_STORAGE_BACKEND_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/storage/box_storage.h>
#include <fp/internal/storage/stack_storage.h>

#include <type_traits>

namespace fp::internal::storage {
template <typename A>
using Backend =
  std::conditional_t<std::is_fundamental_v<A>, StorageStack<A>, StorageBox<A>>;
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_BACKEND_H
