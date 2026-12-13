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
template <template <typename...> typename F>
concept IsFunctor = requires(F<data::Unit> fa) {
    core::Functor<F>::map([](auto x) -> auto { return x; })(fa);
} || requires(F<data::Unit, data::Unit> fa) {
    core::Functor<F>::map([](auto x) -> auto { return x; })(fa);
};

template <typename FA, typename Fn = decltype([](auto x) -> auto { return x; })>
concept HasMap =
  internal::meta::instance::is_instance<FA>
  && internal::meta::arrow::
    is_arrow<Fn, internal::meta::inner_type::inner_type<FA>>
  && requires(FA fa, Fn fn) {
         {
             fa.map(fn)
         } -> std::same_as<internal::meta::rebind::rebind<
           FA, internal::meta::cast::cast<internal::meta::arrow::arrow_result<
                 Fn, internal::meta::inner_type::inner_type<FA>>>>>;
     };
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_FUNCTOR_H
