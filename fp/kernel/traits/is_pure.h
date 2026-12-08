/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_TRAITS_IS_PURE_H
#define __FP_KERNEL_TRAITS_IS_PURE_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  // FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

#include <fp/data/data.h>
#include <fp/internal/meta/meta.h>

#include <concepts>

namespace fp::kernel::traits {
namespace __internal {

    template <typename FA>
    concept HasExtract = requires(FA t) {
        {
            FA::extract(t)
        } -> std::same_as<const internal::meta::cast::cast<
          internal::meta::inner_type::inner_type<FA>>&>;
    };

}  // namespace __internal

template <template <typename> typename F>
concept IsWithPure = requires(data::Unit a) { F<data::Unit>::pure(a); };

template <typename FA>
concept HasPure = __internal::HasExtract<FA>
               && requires(internal::meta::inner_type::inner_type<FA> arg) {
                      {
                          FA::pure(arg)
                      } -> std::same_as<fp::internal::meta::rebind::rebind<
                        FA, fp::internal::meta::cast::cast<
                              fp::internal::meta::inner_type::inner_type<FA>>>>;
                  };
}  // namespace fp::kernel::traits
#endif  // __FP_KERNEL_TRAITS_IS_PURE_H
