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

#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/packing.h>
#include <fp/internal/pack.h>
#include <fp/internal/storage/backend.h>

#include <concepts>
#include <utility>

namespace fp::kernel::mixins::pure {
template <typename FA>
class WithPure {
    using A = internal::meta::applied::type_arg<FA>;
    using Storage = internal::storage::Backend<A>;

    Storage storage;

    template <typename T>
    explicit constexpr WithPure(std::in_place_t, T&& value)
        : storage(Storage::put(std::forward<T>(value))) {}

  public:
    // @sig: pure :: (CanPack T, IsFPValue A) => T -> F<A>
    template <internal::meta::CanPack T>
        requires internal::meta::IsFPValue<A> && requires(T&& x) {
            {
                internal::pack::__internal::__pack_or_forward(
                  std::forward<T>(x)
                )
            } -> std::convertible_to<A>;
        }
    static constexpr auto pure(T&& value) -> FA {
        return FA{WithPure(
          std::in_place,
          internal::pack::__internal::__pack_or_forward(std::forward<T>(value))
        )};
    }

    // @sig: extract :: F<A> -> A
    static constexpr auto extract(const FA& fa) -> const A& {
        return static_cast<const WithPure&>(fa).storage.get();
    }
};
}  // namespace fp::kernel::mixins::pure

#endif  // __FP_KERNEL_MIXINS_WITH_PURE_H
