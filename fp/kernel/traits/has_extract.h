/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_TRAITS_HAS_EXTRACT_H
#define __FP_KERNEL_TRAITS_HAS_EXTRACT_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/cast.h>

#include <concepts>

namespace fp::kernel::traits {
namespace __internal {
    template <typename FA>
    using __value_type = internal::meta::applied::
      type_arg<FA, internal::meta::applied::applied_arity<FA>>;

    template <typename FA>
    inline constexpr bool __has_extract = requires(const FA& fa) {
        { FA::extract(fa) } -> std::same_as<const __value_type<FA>&>;
    };
}  // namespace __internal

// Check the value type before instantiating the context.
template <typename FA>
inline constexpr bool has_extract = requires {
    requires internal::meta::IsFPValue<__internal::__value_type<FA>>
               && __internal::__has_extract<FA>;
};

template <typename FA>
concept HasExtract = internal::meta::IsFPValue<__internal::__value_type<FA>>
                  && __internal::__has_extract<FA>;

}  // namespace fp::kernel::traits
#endif  // __FP_KERNEL_TRAITS_HAS_EXTRACT_H
