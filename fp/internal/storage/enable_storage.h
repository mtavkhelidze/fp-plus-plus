/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_INTERNAL_STORAGE_ENABLE_STORAGE_H
#define __FP_INTERNAL_STORAGE_ENABLE_STORAGE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/cast.h>
#include <fp/internal/storage/backend.h>

#include <utility>

namespace fp::internal::storage {
template <typename FA>
    requires meta::IsFPValue<meta::applied::type_arg<FA>>
struct EnableStorage {
  private:
    using A = meta::applied::type_arg<FA>;
    using Storage = Backend<A>;

    Storage value;

    template <typename FB, typename T>
    friend constexpr auto put(T&& x) -> EnableStorage<FB>;

    template <typename FB>
    friend constexpr auto get(const EnableStorage<FB>& storage) noexcept
      -> decltype(auto);

  protected:
    // @sig: EnableStorage :: T -> EnableStorage<F<A>>
    template <typename T>
    explicit constexpr EnableStorage(std::in_place_t /*unused*/, T&& x)
        : value(Storage::put(std::forward<T>(x))) {}

    // @sig: get :: EnableStorage<F<A>> -> A
    [[nodiscard]] constexpr auto get() const noexcept -> const A& {
        return value.get();
    }
};

// @sig: put :: T -> EnableStorage<F<A>>
template <typename FA, typename T>
constexpr auto put(T&& x) -> EnableStorage<FA> {
    return EnableStorage<FA>(std::in_place, std::forward<T>(x));
}

// @sig: get :: EnableStorage<F<A>> -> A
template <typename FA>
constexpr auto get(const EnableStorage<FA>& storage) noexcept
  -> decltype(auto) {
    return storage.get();
}
}  // namespace fp::internal::storage

#endif  // __FP_INTERNAL_STORAGE_ENABLE_STORAGE_H
