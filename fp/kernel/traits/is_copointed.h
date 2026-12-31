/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_TRAITS_IS_COPOINTED_H
#define __FP_KERNEL_TRAITS_IS_COPOINTED_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/copointed.h>
#include <fp/data/types.h>
#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/cast.h>

#include <concepts>

namespace fp::kernel::traits {
template <template <typename...> typename F>
inline constexpr bool is_copointed = requires(const F<data::Unit>& fa) {
    { core::Copointed<F>::extract(fa) } -> std::same_as<const data::Unit&>;
};

template <template <typename...> typename F>
concept IsCopointed = is_copointed<F>;

template <typename FA>
inline constexpr bool has_extract = requires(const FA& fa) {
    requires internal::meta::IsFPValue<internal::meta::applied::type_arg<FA>>;
    {
        fa.extract()
    } -> std::same_as<const internal::meta::applied::type_arg<FA>&>;
};

template <typename FA>
concept HasExtract = has_extract<FA>;
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_COPOINTED_H
