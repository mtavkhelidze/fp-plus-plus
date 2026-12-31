/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_OPS_PURE_H
#define __FP_KERNEL_OPS_PURE_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/pointed.h>
#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/packing.h>
#include <fp/kernel/traits/is_pointed.h>

#include <concepts>
#include <utility>

namespace fp::kernel::ops {

// @sig: pure :: (Pointed F, CanPack T) => T -> F<cast<T>>
template <template <typename> typename F, internal::meta::CanPack T>
    requires traits::IsPointed<F> && requires(T&& x) {
        {
            core::Pointed<F>::pure(std::forward<T>(x))
        } -> std::same_as<F<internal::meta::cast<T>>>;
    }
constexpr auto pure(T&& x) -> F<internal::meta::cast<T>> {
    return core::Pointed<F>::pure(std::forward<T>(x));
}
}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_PURE_H
