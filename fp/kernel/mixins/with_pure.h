/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_MIXINS_WITH_PURE_H
#define __FP_KERNEL_MIXINS_WITH_PURE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/storage/box_storage.h>
#include <fp/internal/storage/stack_storage.h>

#include <type_traits>
#include <utility>

#ifdef FP_PLUS_PLUS_TESTING
#include <cstring>
#endif

namespace fp::kernel::mixins::pure {

namespace __backend {
    template <typename FA>
    using itype = internal::meta::inner_type::inner_type<FA>;

    template <typename FA, bool = std::is_fundamental_v<itype<FA>>>
    struct selector;

    template <typename FA>
    struct selector<FA, true> {
        using type = internal::storage::StorageStack<FA>;
    };

    template <typename FA>
    struct selector<FA, false> {
        using type = internal::storage::StorageBox<FA>;
    };

    template <typename FA>
    using Backend = selector<FA>;
}  // namespace __backend

/**
 * Mixin for objects with storage backend, ::pure, and extract.
 */
template <typename FA>
struct WithPure : private __backend::Backend<FA>::type {
  private:
    using Base = __backend::Backend<FA>::type;
    using Base::Base;

  public:
    /**
     * Constructs an instance of F from a raw C++ value of type A using the
     * backend storage returning F<A>.
     *
     * Example:
     *   auto val = F::pure(42);  // Constructs F<int> from int 42
     */
    template <typename A>
    static constexpr auto pure(A&& value) -> FA {
        return FA{Base::put(std::forward<A>(value))};
    }

    static constexpr auto extract(const FA& fa) -> decltype(auto) {
        return static_cast<const WithPure<FA>&>(fa).get();
    }

#ifdef FP_PLUS_PLUS_TESTING
    [[nodiscard]] constexpr auto is_box() const -> bool {
        return std::strcmp(this->_tag, "StorageBox") == 0;
    }
    [[nodiscard]] constexpr auto is_stack() const -> bool {
        return std::strcmp(this->_tag, "StorageStack") == 0;
    }
#endif  // FP_PLUS_PLUS_TESTING
};

};  // namespace fp::kernel::mixins::pure

#endif  // __FP_KERNEL_MIXINS_WITH_PURE_H
