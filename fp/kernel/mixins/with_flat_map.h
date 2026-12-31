/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_MIXINS_WITH_FLAT_MAP_H
#define __FP_KERNEL_MIXINS_WITH_FLAT_MAP_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/flatMap.h>

#include <utility>

namespace fp::kernel::mixins::flat_map {
template <typename FA>
struct WithFlatMap {
    // @sig: F<A>.flatMap :: (A -> F<B>) -> F<B>
    template <typename Fn>
    auto flatMap(Fn&& f) const -> decltype(ops::flatMap(std::forward<Fn>(f))(
      std::declval<const FA&>()
    )) {
        return ops::flatMap(std::forward<Fn>(f))(static_cast<const FA&>(*this));
    }
};
}  // namespace fp::kernel::mixins::flat_map

#endif  // __FP_KERNEL_MIXINS_WITH_FLAT_MAP_H
