/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_CORE_POINTED_H
#define __FP_CORE_POINTED_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/cast.h>
#include <fp/internal/pack.h>
#include <fp/internal/storage/enable_storage.h>

#include <concepts>
#include <utility>

namespace fp::core {
template <template <typename> typename F>
struct Pointed {
    // @sig: pure :: T -> F<cast<T>>
    template <typename T, typename FA = F<internal::meta::cast<T>>>
        requires requires(internal::storage::EnableStorage<FA> storage) {
            FA{std::move(storage)};
            requires std::derived_from<
              FA, internal::storage::EnableStorage<FA>>;
        }
    static constexpr auto pure(T&& x) -> FA {
        return FA{internal::storage::put<FA>(
          internal::pack::forward(std::forward<T>(x))
        )};
    }
};
}  // namespace fp::core

#endif  // __FP_CORE_POINTED_H
