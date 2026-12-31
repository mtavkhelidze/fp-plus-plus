/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_OPS_FMAP_H
#define __FP_KERNEL_OPS_FMAP_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/functor.h>
#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/arrow.h>
#include <fp/internal/meta/packing.h>
#include <fp/kernel/traits/is_functor.h>

#include <concepts>
#include <type_traits>
#include <utility>

namespace fp::kernel::ops {

// @sig: fmap :: Functor F => (A -> B) -> F<A> -> F<cast<B>>
inline constexpr auto fmap = []<typename Fn>(Fn&& f)
    requires std::convertible_to<Fn, std::decay_t<Fn>>
{
    namespace meta = internal::meta;

    return [f = std::forward<Fn>(f)]<
             template <typename...> typename F, typename... Args,
             typename A = meta::applied::type_arg<
               F<Args...>, meta::applied::applied_arity<F<Args...>>>>(
             const F<Args...>& fa
           ) -> decltype(auto)
               requires traits::IsFunctor<F>
                     && meta::arrow::IsArrow<Fn, A>
                     && meta::CanPack<meta::arrow::arrow_result<Fn, A>>
                     && requires(const std::decay_t<Fn>& fn) {
                            core::Functor<F>::map(fn, fa);
                        }
    { return core::Functor<F>::map(f, fa); };
};

}  // namespace fp::kernel::ops

#endif  // __FP_KERNEL_OPS_FMAP_H
