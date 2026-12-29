/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_FUNCTOR_H
#define __FP_KERNEL_TRAITS_IS_FUNCTOR_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/core/functor.h>
#include <fp/data/types.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/traits/is_pure.h>

#include <concepts>

namespace fp::kernel::traits {
// Stop after a unary match. A defaulted second parameter may reject Unit.
template <template <typename...> typename F>
inline constexpr bool is_functor = requires {
    requires requires(F<data::Unit> fa) {
        core::Functor<F>::map([](auto x) -> auto { return x; })(fa);
    } || requires(F<data::Unit, data::Unit> fa) {
        core::Functor<F>::map([](auto x) -> auto { return x; })(fa);
    };
};

template <template <typename...> typename F>
concept IsFunctor = is_functor<F>;

namespace __internal {
    using __map_witness = decltype([](auto x) -> auto { return x; });

    template <typename FA, typename Fn>
    inline constexpr bool __has_map = requires(FA fa, Fn fn) {
        {
            fa.map(fn)
        } -> std::same_as<internal::meta::rebind<
          FA, internal::meta::cast<internal::meta::arrow::arrow_result<
                Fn, internal::meta::applied::type_arg<FA>>>>>;
    };
}  // namespace __internal

template <typename FA, typename Fn = __internal::__map_witness>
inline constexpr bool has_map = requires {
    requires internal::meta::arrow::IsArrow<
               Fn, internal::meta::applied::type_arg<FA>>
               && __internal::__has_map<FA, Fn>;
};

template <typename FA, typename Fn = __internal::__map_witness>
concept HasMap =
  internal::meta::arrow::IsArrow<Fn, internal::meta::applied::type_arg<FA>>
  && __internal::__has_map<FA, Fn>;
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_FUNCTOR_H
