/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_STORAGE_BOX_STORAGE_H
#define __FP_INTERNAL_STORAGE_BOX_STORAGE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <memory>
#include <utility>

namespace fp::internal::storage {
template <typename A>
class StorageBox {
    std::shared_ptr<const A> value;

    explicit StorageBox(std::shared_ptr<const A> x) noexcept
        : value(std::move(x)) {}

  public:
    // Suppress implicit moves. Copying the handle keeps both owners populated.
    StorageBox(const StorageBox&) noexcept = default;
    auto operator=(const StorageBox&) noexcept -> StorageBox& = default;

    // @sig: put :: T -> StorageBox<A>
    template <typename T>
    [[nodiscard]] static auto put(T&& x) -> StorageBox {
        return StorageBox{std::make_shared<const A>(std::forward<T>(x))};
    }

    // @sig: get :: StorageBox<A> -> A
    [[nodiscard]] auto get() const noexcept -> const A& { return *value; }
};
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_BOX_STORAGE_H
