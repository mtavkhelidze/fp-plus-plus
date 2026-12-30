/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_APPLY_H
#define __FP_KERNEL_TRAITS_IS_APPLY_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/apply.h>
#include <fp/data/types.h>
#include <fp/internal/meta/rebind.h>
#include <fp/kernel/ops/identity.h>
#include <fp/kernel/traits/is_functor.h>

#include <concepts>
#include <type_traits>

namespace fp::kernel::traits {
namespace __internal {
    struct __ap_witness {
        // @sig: operator() :: Unit -> String
        auto operator()(data::Unit) const -> data::String;
    };

    // For Either, keep the left type fixed while the right type changes.
    template <template <typename...> typename F, typename... Fixed>
    inline constexpr bool __has_ap_instance = requires(
      const F<Fixed..., __ap_witness>& ff, const F<Fixed..., data::Unit>& fa
    ) {
        {
            core::Apply<F>::ap(ff)(fa)
        } -> std::same_as<F<Fixed..., data::String>>;
    };
}  // namespace __internal

template <template <typename...> typename F>
inline constexpr bool is_apply = requires {
    requires IsFunctor<F>;
    requires __internal::__has_ap_instance<F>
               || __internal::__has_ap_instance<F, data::Unit>;
};

template <template <typename...> typename F>
concept IsApply = IsFunctor<F>
               && (__internal::__has_ap_instance<F>
                   || __internal::__has_ap_instance<F, data::Unit>);

template <typename FA>
inline constexpr bool has_ap = requires(
  const FA& fa,
  const internal::meta::
    rebind<FA, std::remove_const_t<decltype(ops::identity)>>& ff
) { fa.ap(ff); };

template <typename FA>
concept HasAp = has_ap<FA>;
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_APPLY_H
