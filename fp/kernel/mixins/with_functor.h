/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_MIXINS_WITH_FUNCTOR_H
#define __FP_KERNEL_MIXINS_WITH_FUNCTOR_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/ops.h>

#include <utility>

namespace fp::kernel::mixins::functor {

template <typename FA>
struct WithFunctor {
    // @sig: F<A>.map :: (A -> B) -> F<cast<B>>
    template <typename Fn>
    auto map(Fn&& f) const
      -> decltype(ops::fmap(std::forward<Fn>(f))(std::declval<const FA&>())) {
        return ops::fmap(std::forward<Fn>(f))(static_cast<FA const&>(*this));
    }

    // derivatives

    // @sig: F<A>.as :: B -> F<B>
    auto as(auto&& b) const -> decltype(auto) {
        return ops::as(std::forward<decltype(b)>(b))(
          static_cast<FA const&>(*this)
        );
    }

    // @sig: F<A>.discard :: F<Unit>
    auto discard() const -> decltype(auto) {
        return ops::discard(static_cast<FA const&>(*this));
    }

    // @sig: F<A>.fproduct :: (A -> B) -> F<Tuple<A, B>>
    auto fproduct(auto&& f) const -> decltype(auto) {
        return ops::fproduct(std::forward<decltype(f)>(f))(
          static_cast<FA const&>(*this)
        );
    }
};
}  // namespace fp::kernel::mixins::functor
#endif  // __FP_KERNEL_MIXINS_WITH_FUNCTOR_H
