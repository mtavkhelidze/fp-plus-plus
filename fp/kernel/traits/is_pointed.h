/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_TRAITS_IS_POINTED_H
#define __FP_KERNEL_TRAITS_IS_POINTED_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/pointed.h>
#include <fp/data/types.h>

#include <concepts>

namespace fp::kernel::traits {
template <template <typename...> typename F>
inline constexpr bool is_pointed = requires {
    { core::Pointed<F>::pure(data::Unit{}) } -> std::same_as<F<data::Unit>>;
};

template <template <typename...> typename F>
concept IsPointed = is_pointed<F>;
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_POINTED_H
