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

#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/rebind.h>
#include <fp/internal/meta/value_type.h>

#include <type_traits>

namespace fp::internal::storage {

/**
 * Copy-only, always-initialized storage for fundamental types only.
 *
 * No move operations allowed.
 * Construction requires a value; no empty state is possible.
 */
template <class Container>
    requires meta::applied::is_unary_applied<Container>
          && std::is_fundamental_v<meta::applied::value_type<Container>>
struct StorageStack {
  private:
    using A = meta::applied::value_type<Container>;
    A value;

    constexpr StorageStack(const A& v) noexcept : value(v) {}  // NOLINT
    constexpr StorageStack(A&& v) noexcept : value(v) {}       // NOLINT

  protected:
    constexpr StorageStack(const StorageStack& other) noexcept
        : value(other.value) {}
    constexpr auto operator=(const StorageStack& other) noexcept
      -> StorageStack& = default;
    constexpr ~StorageStack() noexcept = default;

  public:
    StorageStack() noexcept = delete;
    StorageStack(StorageStack&&) noexcept = delete;
    auto operator=(StorageStack&&) noexcept -> StorageStack& = delete;

  protected:
    constexpr auto get() const noexcept -> const A& { return value; }

    /**
     * Constructs the derived container from a raw C++ type `T`.
     *
     * Here, `T` is the raw C++ type used as input,
     * and `U` is the normalized FP type (decayed `T`).
     * The function returns an instance of the derived container,
     * i.e., `rebind<Container, U>`.
     */
    template <typename T>
    static auto put(T&& value) noexcept {
        using U = meta::cast<T>;
        using Derived = meta::rebind<Container, U>;
        return Derived{std::forward<T>(value)};
    }

#ifdef FP_PLUS_PLUS_TESTING
    static constexpr const char* _tag = "StorageStack";
#endif
};
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_STACK_STORAGE_H
