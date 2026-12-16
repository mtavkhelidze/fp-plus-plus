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

#include <fp/internal/meta/rebind.h>
#include <fp/internal/meta/value_type.h>
#include <fp/internal/storage/box.h>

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

    using Box = Box<A>;
    Box box;

    StorageBox(const Box& b) noexcept : box(b) {}  // NOLINT

  protected:
    StorageBox(const StorageBox& other) noexcept = default;
    auto operator=(const StorageBox& other) noexcept -> StorageBox& = default;
    ~StorageBox() noexcept = default;

  public:
    StorageBox() noexcept = delete;
    StorageBox(StorageBox&&) noexcept = delete;
    auto operator=(StorageBox&&) noexcept -> StorageBox& = delete;

  protected:
    constexpr auto get() const noexcept -> const A& { return box.get(); }

    /**
     * Boxes a raw value of type T, normalizing it to the FP type U (A),
     *        rebinds the container to U, and returns the derived container.
     *
     * Precondition: the input must normalise to a nonempty box.
     *
     * T - raw C++ type of the value to be boxed.
     * U (A) - normalized FP type stored inside the Box.
     */
    template <typename T>
    static auto put(T&& value) {
        auto box = Box(std::forward<T>(value));
        using U = typename decltype(box)::kind;
        using Derived = meta::rebind<Container, U>;
        return Derived{box};
    }

#ifdef FP_PLUS_PLUS_TESTING
    static constexpr const char* _tag = "StorageBox";
#endif
};

}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_BOX_STORAGE_H
