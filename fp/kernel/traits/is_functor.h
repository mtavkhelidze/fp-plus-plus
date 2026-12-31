/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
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
#include <fp/kernel/ops/identity.h>

#include <concepts>
#include <utility>

namespace fp::kernel::traits {
namespace __internal {
    struct __map_witness {
        // @sig: operator() :: Unit -> String
        auto operator()(data::Unit) const -> data::String;
    };

    template <template <typename...> typename F, typename... Fixed>
    inline constexpr bool __has_map_instance =
      requires(const __map_witness& f, const F<Fixed..., data::Unit>& fa) {
          {
              core::Functor<F>::map(f, fa)
          } -> std::same_as<F<Fixed..., data::String>>;
      };
}  // namespace __internal

// Stop after a unary match. A defaulted second parameter may reject Unit.
template <template <typename...> typename F>
inline constexpr bool is_functor = requires {
    requires __internal::__has_map_instance<F>
               || __internal::__has_map_instance<F, data::Unit>;
};

template <template <typename...> typename F>
concept IsFunctor = __internal::__has_map_instance<F>
                 || __internal::__has_map_instance<F, data::Unit>;

template <typename FA, typename Fn = decltype(ops::identity)>
inline constexpr bool has_map = requires(const FA& fa, Fn&& fn) {
    {
        fa.map(std::forward<Fn>(fn))
    } -> std::same_as<internal::meta::rebind<
      FA, internal::meta::cast<internal::meta::arrow::arrow_result<
            Fn, internal::meta::applied::type_arg<FA>>>>>;
};

template <typename FA, typename Fn = decltype(ops::identity)>
concept HasMap = has_map<FA, Fn>;
}  // namespace fp::kernel::traits

#endif  // __FP_KERNEL_TRAITS_IS_FUNCTOR_H
