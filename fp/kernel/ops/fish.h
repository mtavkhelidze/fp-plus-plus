/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_FISH_H
#define __FP_KERNEL_OPS_FISH_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/meta.h>
#include <fp/kernel/ops/extract.h>
#include <fp/kernel/ops/fmap.h>

namespace fp::kernel::ops {

// @sig: fish :: (A -> F<B>) -> (B -> F<C>) -> A -> F<C>
template <typename FFn>
constexpr auto fish(FFn&& ffn) {
    return
      [ffn =
         std::forward<FFn>(ffn)]<typename FGn>(FGn&& fgn) -> decltype(auto) {
          return [ffn, fgn]<typename A>(const A& a) -> decltype(auto)
                     requires(
                       internal::meta::arrow::is_arrow<FFn, A>
                       && internal::meta::arrow::is_arrow<
                         FGn, internal::meta::inner_type::inner_type<
                                internal::meta::arrow::arrow_result<FFn, A>>>

                     )

          { return fgn(extract(ffn(a))); };
      };
};
}  // namespace fp::kernel::ops
#endif  // __FP_KERNEL_OPS_FISH_H
