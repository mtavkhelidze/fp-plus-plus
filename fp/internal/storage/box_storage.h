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

#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/value_type.h>
#include <fp/internal/storage/box.h>

#include <utility>

namespace fp::internal::storage {
/**
 * StorageBox: Immutable boxed value storage for non-trivial types.
 *
 * - No move operations allowed.
 * - Copy operations allowed.
 * - Constructed only via static put().
 * - Always contains a valid boxed value; no empty state.
 */
template <class Container>
    requires meta::applied::is_unary_applied<Container>
          && (!std::is_fundamental_v<meta::applied::value_type<Container>>)
struct StorageBox {
  private:
    using A = meta::applied::value_type<Container>;

    using Stored = Box<meta::cast<A>>;
    Stored box;

    StorageBox(const Stored& b) noexcept : box(b) {}  // NOLINT

  protected:
    StorageBox(const StorageBox& other) noexcept = default;
    auto operator=(const StorageBox& other) noexcept -> StorageBox& = default;
    ~StorageBox() noexcept = default;

  public:
    StorageBox() noexcept = delete;
    StorageBox(StorageBox&&) noexcept = delete;
    auto operator=(StorageBox&&) noexcept -> StorageBox& = delete;

  protected:
    constexpr auto get() const noexcept -> decltype(auto) { return box.get(); }

    /// Apply the deduction rules even when the container type was explicit.
    template <typename T>
    static auto put(T&& value) -> Container {
        return Container{Stored(std::forward<T>(value))};
    }

#ifdef FP_PLUS_PLUS_TESTING
    static constexpr const char* _tag = "StorageBox";
#endif
};

}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_BOX_STORAGE_H
