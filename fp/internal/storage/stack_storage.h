/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_STORAGE_STACK_STORAGE_H
#define __FP_INTERNAL_STORAGE_STACK_STORAGE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

namespace fp::internal::storage {
template <typename A>
class StorageStack {
    A value;

    explicit constexpr StorageStack(A x) noexcept : value(x) {}

  public:
    // @sig: put :: A -> StorageStack<A>
    [[nodiscard]] static constexpr auto put(A x) noexcept -> StorageStack {
        return StorageStack{x};
    }

    // @sig: get :: StorageStack<A> -> A
    [[nodiscard]] constexpr auto get() const noexcept -> const A& {
        return value;
    }
};
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_STACK_STORAGE_H
