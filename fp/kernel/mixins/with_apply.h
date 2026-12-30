/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_MIXINS_WITH_APPLY_H
#define __FP_KERNEL_MIXINS_WITH_APPLY_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/ops.h>

#include <utility>

namespace fp::kernel::mixins::apply {

template <typename FA>
struct WithApply {
    // @sig: F<A>.ap :: F<A -> B> -> F<B>
    template <typename FFn>
        requires requires(const FFn& ff, const FA& fa) {
            kernel::ops::ap(ff)(fa);
        }
    auto ap(const FFn& ff) const -> auto {
        return kernel::ops::ap(ff)(static_cast<FA const&>(*this));
    }

    // @sig: F<A>.map2 :: (A -> B -> C) -> F<B> -> F<C>
    template <typename FFn>
    auto map2(FFn&& ff) const -> auto {
        return kernel::ops::map2(std::forward<FFn>(ff))(
          static_cast<FA const&>(*this)
        );
    }

    // @sig: F<A>.product :: F<B> -> F<Tuple<A, B>>
    template <typename B>
    auto product(const B& b) const -> auto {
        return kernel::ops::product(static_cast<FA const&>(*this))(b);
    }

    // @sig: F<A>.zip :: F<B> -> F<Tuple<A, B>>
    template <typename FB>
    auto zip(const FB& fb) const -> auto {
        return kernel::ops::zip(static_cast<FA const&>(*this))(fb);
    }

    // @sig: F<A>.zipWith :: (A -> B -> C) -> F<B> -> F<C>
    template <typename Fn>
    auto zipWith(Fn&& ff) const -> auto {
        return kernel::ops::zipWith(std::forward<Fn>(ff))(
          static_cast<FA const&>(*this)
        );
    }

    // @sig: F<A>.andThen :: F<B> -> F<B>
    template <typename FB>
    auto andThen(const FB& fb) const -> auto {
        return kernel::ops::andThen(static_cast<FA const&>(*this))(fb);
    }

    // @sig: F<A>.before :: F<B> -> F<A>
    template <typename FB>
    auto before(const FB& fb) const -> auto {
        return kernel::ops::before(static_cast<FA const&>(*this))(fb);
    }
};
}  // namespace fp::kernel::mixins::apply
#endif  // __FP_KERNEL_MIXINS_WITH_APPLY_H
